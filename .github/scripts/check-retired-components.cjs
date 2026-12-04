'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path'),os=require('node:os'),{spawn}=require('node:child_process');
if(process.platform!=='win32')throw Error('Windows is required for this cleanup check.');
const {retire}=require(path.resolve(process.argv[2],'retired-components.js'));
const wait=ms=>new Promise(r=>setTimeout(r,ms));
(async()=>{
 const root=fs.mkdtempSync(path.join(os.tmpdir(),"RaidFlow cleanup ' " )),own=path.join(root,'own'),other=path.join(root,'other');fs.mkdirSync(own);fs.mkdirSync(other);const children=[];
 try{
  const original=path.join(process.env.SystemRoot,'System32','cmd.exe');
  for(const dir of [own,other]){const exe=path.join(dir,'CollectionWatcher.exe');fs.copyFileSync(original,exe);const child=spawn(exe,['/d','/q'],{windowsHide:true,stdio:['pipe','ignore','ignore']});children.push(child);}
  await wait(1000);for(const child of children){assert.equal(child.exitCode,null);assert(child.pid);}
  const report=await retire({root:own});assert.deepEqual(report.removed,['CollectionWatcher.exe']);assert.deepEqual(report.failed,[]);assert.equal(fs.existsSync(path.join(own,'CollectionWatcher.exe')),false);
  assert.equal(fs.existsSync(path.join(other,'CollectionWatcher.exe')),true);assert.equal(children[1].exitCode,null);process.kill(children[1].pid,0);
  assert.deepEqual(await retire({root:own}),{removed:[],failed:[]});console.log('PASS: locked retired executable removed; same-name process in another folder left running; second run is harmless.');
 }finally{for(const child of children){child.stdin?.destroy();if(child.exitCode===null)try{child.kill();}catch{}}await wait(1000);fs.rmSync(root,{recursive:true,force:true});}
})().catch(error=>{console.error(error);process.exitCode=1;});
