"""Assemble compiled RaidFlow files against the pinned official Electron runtime."""
import hashlib,io,json,pathlib,struct,sys,urllib.request,zipfile

def digest(data):return hashlib.sha256(data).hexdigest()
def reconstruct_asar(bundle,config,previous_asar=None):
 delta=config['asar_delta']
 if previous_asar:base=pathlib.Path(previous_asar).read_bytes()
 else:
  with urllib.request.urlopen(delta['base_url'],timeout=120)as response:base=response.read()
 assert digest(base)==delta['base_sha256'],'Previous compiled archive mismatch'
 result=bytearray(bundle.read(delta['header']))
 for part in delta['parts']:
  if 'offset'in part:
   offset=part['offset'];length=part['size'];assert isinstance(offset,int)and isinstance(length,int)and offset>=0 and length>=0 and offset+length<=len(base)
   data=base[offset:offset+length]
  else:data=bundle.read(part['entry'])
  assert len(data)==part['size']
  result.extend(data)
 assert digest(result)==delta['sha256'],'Reconstructed compiled archive mismatch'
 return bytes(result)
def assemble(bundle_path,outdir,official_zip=None,previous_asar=None):
 outdir=pathlib.Path(outdir);outdir.mkdir(parents=True,exist_ok=True)
 with zipfile.ZipFile(bundle_path)as bundle:
  config=json.loads(bundle.read('distribution.json'));version=config['version']
  assert not any(row['filename'].replace('\\','/').split('/')[-1].lower() in {'collectionwatcher.exe','gamevisibility.exe','nativeglass.exe'} for row in config['entries']), 'Retired OCR executable must not be distributed'
  app=reconstruct_asar(bundle,config,previous_asar)if config.get('asar_delta')else bundle.read('payload/resources/app.asar')
  if official_zip:base_data=pathlib.Path(official_zip).read_bytes()
  else:
   with urllib.request.urlopen(config['electron_url'],timeout=120)as r:base_data=r.read()
  assert digest(base_data)==config['electron_sha256'],'Official Electron archive mismatch'
  official=zipfile.ZipFile(io.BytesIO(base_data));exe=bytearray(official.read('electron.exe'))
  assert digest(exe)==config['base_exe_sha256']
  patch=io.BytesIO(bundle.read('electron.patch'));assert patch.read(8)==b'RFPATCH1'
  size,count=struct.unpack('<QI',patch.read(12));exe.extend(b'\0'*max(0,size-len(exe)));del exe[size:]
  for _ in range(count):
   offset,length=struct.unpack('<QI',patch.read(12));data=patch.read(length);assert len(data)==length and offset+length<=size;exe[offset:offset+length]=data
  assert patch.read()==b'' and digest(exe)==config['target_exe_sha256'],'Application executable mismatch'
  payload=outdir/'payload.zip'
  with zipfile.ZipFile(payload,'w',zipfile.ZIP_DEFLATED,compresslevel=6)as archive:
   for row in config['entries']:
    name=row['filename']
    if name=='resources/app.asar':data=app
    elif name=='RaidFlow.exe':data=exe
    elif 'payload/'+name in bundle.namelist():data=bundle.read('payload/'+name)
    else:data=official.read(name)
    assert len(data)==row['size'] and digest(data)==row['sha256'],name
    info=zipfile.ZipInfo(name,tuple(row['date_time']))
    for attr in ['compress_type','create_system','create_version','extract_version','internal_attr','external_attr','flag_bits','volume']:setattr(info,attr,row[attr])
    info.extra=bytes.fromhex(row['extra']);info.comment=bytes.fromhex(row['comment'])
    archive.writestr(info,data,compress_type=info.compress_type,compresslevel=6)
  bootstrap=bundle.read('setup.exe');assert digest(bootstrap)==config['setup_sha256']
  installer=outdir/f'RaidFlow-Installation-{version}.exe'
  with installer.open('wb')as dst:
   dst.write(bootstrap)
   with payload.open('rb')as source:
    while True:
     chunk=source.read(1024*1024)
     if not chunk:break
     dst.write(chunk)
   dst.write(struct.pack('<q8s',payload.stat().st_size,bytes.fromhex(config['footer_tag'])))
  payload.unlink()
  (outdir/f'app-{version}.asar').write_bytes(app)
  signed=bundle.read('raidflow-update.json');(outdir/'raidflow-update.json').write_bytes(signed)
  release=json.loads(json.loads(signed)['payload']);assert release['version']==version and release['sha256']==digest(app) and release['size']==len(app)
  sums='\n'.join(digest(p.read_bytes())+'  '+p.name for p in sorted(outdir.iterdir())if p.is_file()and p.name!='SHA256SUMS.txt')+'\n';(outdir/'SHA256SUMS.txt').write_text(sums)
  print('Compiled files verified; installer and signed update prepared:',version)
if __name__=='__main__':assemble(sys.argv[1],sys.argv[2],sys.argv[3]if len(sys.argv)>3 else None,sys.argv[4]if len(sys.argv)>4 else None)
