import {build} from 'esbuild';import fs from 'fs';
const r=await build({entryPoints:['app.js'],bundle:true,minify:true,format:'esm',write:false,loader:{'.stl':'binary','.glb':'binary'},legalComments:'eof'});
const js=r.outputFiles[0].text.replace(/<\/script/g,'<\\/script');
fs.writeFileSync('out.html',fs.readFileSync('page.html','utf8').replace('/*BUNDLE*/',()=>js));console.log(fs.statSync('out.html').size);
