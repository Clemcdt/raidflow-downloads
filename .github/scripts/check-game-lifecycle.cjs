'use strict';
const assert=require('assert/strict'),fs=require('fs'),path=require('path'),os=require('os'),{execFileSync}=require('child_process');
if(process.platform!=='win32'){console.log('Windows lifecycle integration requires Windows.');process.exit(0);}
const source=path.resolve(process.argv[2]||path.join(__dirname,'../desktop')),modulePath=path.join(source,'game-lifecycle.js'),script=path.join(source,'rob-run-watch.ps1'),root=fs.mkdtempSync(path.join(os.tmpdir(),'RaidFlow-lifecycle-')),userData=path.join(root,'user'),appData=path.join(root,'roaming'),powershell=path.join(process.env.SystemRoot,'System32','WindowsPowerShell','v1.0','powershell.exe');
fs.mkdirSync(userData,{recursive:true});fs.mkdirSync(appData,{recursive:true});const {setup,encode}=require(modulePath),sleep=ms=>new Promise(r=>setTimeout(r,ms));
(async()=>{
 const result=execFileSync(powershell,['-NoProfile','-NonInteractive','-EncodedCommand',encode(`& ([scriptblock]::Create([IO.File]::ReadAllText('${script.replace(/'/g,"''")}'))) -SelfTest`)],{encoding:'utf8',timeout:15000});assert.match(result,/PASS:/);console.log(result.trim());
 const fixture=path.resolve(__dirname,'../fixtures/market-title.png');assert(fs.existsSync(fixture),'Real shifted-title fixture is required');const inventoryRoot=path.join(root,'synthetic-inventory');fs.mkdirSync(inventoryRoot);
 const fixtureGenerator=`
 Add-Type -AssemblyName System.Drawing
 $templates=Get-Content -LiteralPath '${path.join(source,'menu-screen-templates.json').replace(/'/g,"''")}' -Raw|ConvertFrom-Json
 $root='${inventoryRoot.replace(/'/g,"''")}'
 $cases=@()
 foreach($kind in @('personal','vehicle','other-storage','vehicle-cargo-active')){
  $bitmap=New-Object Drawing.Bitmap(1884,299)
  $graphics=[Drawing.Graphics]::FromImage($bitmap);$graphics.Clear([Drawing.Color]::FromArgb(32,32,32))
  $names=@('bag','equipment')
  if($kind -eq 'vehicle'){$names+= 'vehicle-cargo'}
  if($kind -eq 'vehicle-cargo-active'){$names+= 'vehicle-trunk'}
  if($kind -ne 'personal'){$font=[Drawing.Font]::new('Arial',20,[Drawing.FontStyle]::Bold,[Drawing.GraphicsUnit]::Pixel);try{$graphics.DrawString('OTHER STORAGE',$font,[Drawing.Brushes]::White,620,140)}finally{$font.Dispose()}}
  foreach($t in $templates){if($names -notcontains $t.name){continue};$scale=1884.0/$t.referenceWidth
   for($y=0;$y -lt $t.rows.Count;$y++){for($x=0;$x -lt $t.rows[$y].Length;$x++){if($t.rows[$y][$x] -eq '1'){
    $left=[single](($t.x+$x*$t.width/[double]$t.rows[$y].Length)*$scale)
    $top=[single](($t.y+$y*$t.height/[double]$t.rows.Count)*$scale)
    $graphics.FillRectangle([Drawing.Brushes]::White,$left,$top,[single]($t.width*$scale/$t.rows[$y].Length),[single]($t.height*$scale/$t.rows.Count))
   }}}
  }
  $file=$kind+'.png';$graphics.Dispose();$bitmap.Save((Join-Path $root $file),[Drawing.Imaging.ImageFormat]::Png);$bitmap.Dispose()
  $expected=6;if($kind -eq 'personal'){$expected=5};if($kind -eq 'other-storage'){$expected=4}
  $cases+=@{file=$file;width=1884;height=994;expected=$expected;cursor=$true}
 }
 $cases|ConvertTo-Json|Set-Content -LiteralPath (Join-Path $root 'inventory-cases.json') -Encoding UTF8
 `;
 execFileSync(powershell,['-NoProfile','-NonInteractive','-EncodedCommand',encode(fixtureGenerator)],{encoding:'utf8',timeout:15000});
 const menuScript=path.join(source,'menu-screen.ps1');const menuResult=execFileSync(powershell,['-NoProfile','-NonInteractive','-EncodedCommand',encode(`& ([scriptblock]::Create([IO.File]::ReadAllText('${menuScript.replace(/'/g,"''")}'))) -Root '${source.replace(/'/g,"''")}' -SelfTest -FixturePath '${fixture.replace(/'/g,"''")}' -InventoryFixtureRoot '${inventoryRoot.replace(/'/g,"''")}'`)],{encoding:'utf8',timeout:45000});assert.match(menuResult,/PASS:/);console.log(menuResult.trim());
 let quits=0;const c=setup({app:{getPath:name=>name==='userData'?userData:appData},enabled:true,onQuit:()=>quits++});
 try{
  const status=await c.set(true);assert.equal(status.ready,true,status.error);assert.equal(status.enabled,true);
  const folder=path.join(userData,'game-lifecycle'),cfg=JSON.parse(fs.readFileSync(path.join(folder,'config.json'))),shortcut=path.join(appData,'Microsoft','Windows','Start Menu','Programs','Startup','RaidFlow - ROB RUN.lnk');assert(fs.existsSync(shortcut));assert(fs.existsSync(path.join(folder,'watch.ps1')));
  const actual=execFileSync(powershell,['-NoProfile','-NonInteractive','-EncodedCommand',encode(`$w=New-Object -ComObject WScript.Shell;$l=$w.CreateShortcut('${shortcut.replace(/'/g,"''")}');@{Target=$l.TargetPath;Args=$l.Arguments;Description=$l.Description}|ConvertTo-Json -Compress`)],{encoding:'utf8',timeout:10000});const link=JSON.parse(actual.trim());assert.equal(link.Description,'RaidFlow ROB RUN companion');assert.equal(link.Target.toLowerCase(),powershell.toLowerCase());assert(link.Args.includes('-EncodedCommand'));
  fs.writeFileSync(path.join(folder,'quit.json'),JSON.stringify({pid:process.pid,session:'stale'}));await sleep(1300);assert.equal(quits,0);
  fs.writeFileSync(path.join(folder,'quit.json'),JSON.stringify({pid:process.pid,session:cfg.session}));await sleep(1300);assert.equal(quits,1);
  assert.equal((await c.set(false)).ready,true);assert(!fs.existsSync(shortcut));await sleep(2400);console.log('PASS: hidden Windows startup shortcut, running watcher, stale-session protection, graceful close request and disable cleanup.');
 }finally{await c.set(false);c.stop();await sleep(2500);fs.rmSync(root,{recursive:true,force:true});}
})().catch(error=>{console.error(error);process.exitCode=1;});
