import * as T from 'three';
import { OrbitControls } from 'three/examples/jsm/controls/OrbitControls.js';
import { STLLoader } from 'three/examples/jsm/loaders/STLLoader.js';
import { GLTFLoader } from 'three/examples/jsm/loaders/GLTFLoader.js';
import { RoomEnvironment } from 'three/examples/jsm/environments/RoomEnvironment.js';
import { RoundedBoxGeometry } from 'three/examples/jsm/geometries/RoundedBoxGeometry.js';
import * as BU from 'three/examples/jsm/utils/BufferGeometryUtils.js';
import baseB from './base.stl'; import lidB from './lid.stl'; import buttonB from './button.stl';
import sliderB from './slider.stl'; import cupB from './motor_cup.stl'; import pcbB from './pcb.glb';

const $ = id => document.getElementById(id);
const stage = $('stage');
const calm = matchMedia('(prefers-reduced-motion: reduce)').matches;
const renderer = new T.WebGLRenderer({ antialias: true, alpha: true });
renderer.setPixelRatio(Math.min(devicePixelRatio, 2));
renderer.toneMapping = T.ACESFilmicToneMapping;
renderer.toneMappingExposure = 1.05;
renderer.shadowMap.enabled = true;
renderer.shadowMap.type = T.PCFSoftShadowMap;
stage.prepend(renderer.domElement);
const cv = renderer.domElement;
const scene = new T.Scene();
scene.environment = new T.PMREMGenerator(renderer).fromScene(new RoomEnvironment(), 0.04).texture;
scene.environmentIntensity = 0.55;
const camera = new T.PerspectiveCamera(30, 1, 5, 1500);
const ctl = new OrbitControls(camera, cv);
ctl.enableDamping = true; ctl.enablePan = false; ctl.minDistance = 90; ctl.maxDistance = 520;
const sun = new T.DirectionalLight(0xfff4e6, 2.4);
sun.position.set(-70, 130, 80); sun.castShadow = true;
sun.shadow.mapSize.set(2048, 2048); sun.shadow.radius = 5; sun.shadow.bias = -0.0006; sun.shadow.normalBias = 0.15;
Object.assign(sun.shadow.camera, { left: -90, right: 90, top: 110, bottom: -90, near: 10, far: 400 });
scene.add(sun);
const rim = new T.DirectionalLight(0xcfe6ff, 0.9); rim.position.set(90, 50, -90); scene.add(rim);

const root = new T.Group(); scene.add(root);
const device = new T.Group(); root.add(device);

function printed(color) {
  const m = new T.MeshStandardMaterial({ color, roughness: 0.62, metalness: 0 });
  m.onBeforeCompile = s => {
    s.vertexShader = s.vertexShader.replace('#include <common>', '#include <common>\nvarying vec3 vP; varying vec3 vN2;')
      .replace('#include <begin_vertex>', '#include <begin_vertex>\nvP = position; vN2 = normal;');
    s.fragmentShader = s.fragmentShader.replace('#include <common>', '#include <common>\nvarying vec3 vP; varying vec3 vN2;')
      .replace('#include <normal_fragment_maps>', `#include <normal_fragment_maps>
        float side = 1.0 - smoothstep(0.75, 0.98, abs(vN2.z));
        float lz = vP.z / 0.28;
        float fade = 1.0 - smoothstep(0.25, 0.7, fwidth(lz));
        float tl = (vP.x + vP.y) / 0.62;
        float tfade = (1.0 - side) * (1.0 - smoothstep(0.25, 0.7, fwidth(tl)));
        vec3 up = normalize((viewMatrix * vec4(0.0, 1.0, 0.0, 0.0)).xyz);
        vec3 along = normalize((viewMatrix * vec4(1.0, 0.0, -1.0, 0.0)).xyz);
        normal = normalize(normal + up * sin(lz * 6.2832) * 0.2 * fade * side + along * sin(tl * 6.2832) * 0.07 * tfade);`);
  };
  return m;
}
const shellMat = printed(0x2c6277), accMat = printed(0xf0b429), cupMat = printed(0xf0b429);
const std = (color, roughness = 0.5, metalness = 0) => new T.MeshStandardMaterial({ color, roughness, metalness });
const steel = std(0xc9ced1, 0.28, 1), gold = std(0xd9b25a, 0.35, 1), black = std(0x15181a, 0.55);

const parts = {};
function part(name, lift) {
  const g = new T.Group(); g.userData.lift = lift; device.add(g); parts[name] = g; return g;
}
function zup(g) { const z = new T.Group(); z.rotation.x = -Math.PI / 2; g.add(z); return z; }
function add(g, geo, mat, x = 0, y = 0, z = 0) {
  const m = new T.Mesh(geo, mat); m.position.set(x, y, z); m.castShadow = m.receiveShadow = true; g.add(m); return m;
}
const buf = u => u.buffer.slice(u.byteOffset, u.byteOffset + u.byteLength);
function stl(u, mat, g) {
  let geo = new STLLoader().parse(buf(u)); geo = BU.toCreasedNormals(geo, 0.5);
  return add(zup(g), geo, mat);
}
function text(w, h, draw) {
  const c = document.createElement('canvas'); c.width = w; c.height = h; draw(c.getContext('2d'), w, h);
  const t = new T.CanvasTexture(c); t.colorSpace = T.SRGBColorSpace; t.anisotropy = 8; return t;
}
function wire(g, pts, color, r = 0.55) {
  const c = new T.CatmullRomCurve3(pts.map(p => new T.Vector3(...p)));
  return add(g, new T.TubeGeometry(c, 48, r, 8), std(color, 0.45));
}
const cyl = (r, h, n = 48) => new T.CylinderGeometry(r, r, h, n).rotateX(Math.PI / 2);

const baseG = part('base', 0); stl(baseB, shellMat, baseG);
const cupG = part('cup', -20); stl(cupB, cupMat, cupG);
const lidG = part('lid', 62); stl(lidB, shellMat, lidG);
const btnG = part('button', 80); stl(buttonB, accMat, btnG);
const slG = part('slider', 80); stl(sliderB, accMat, slG);

const motG = part('motor', -9), mz = zup(motG);
add(mz, cyl(5, 2.6), steel, 0, 0, 0.1);
add(mz, cyl(3.4, 0.1), std(0x9aa1a5, 0.4, 1), 0, 0, 1.45);

const batG = part('battery', 15), bz = zup(batG);
const foil = std(0xb9bfc2, 0.38, 0.75);
add(bz, new RoundedBoxGeometry(34, 20, 5.4, 4, 1.4), foil, -1, 0, 4.4);
add(bz, new RoundedBoxGeometry(2.6, 17, 3.6, 3, 0.6), std(0xd8a21c, 0.45), 16.6, 0, 4.2);
const bl = new T.Mesh(new T.PlaneGeometry(26, 11), new T.MeshStandardMaterial({ transparent: true, roughness: 0.6, map: text(1040, 440, (c, w) => {
  c.fillStyle = '#20282c'; c.textAlign = 'center'; c.font = '700 130px Arial'; c.fillText('LiPo 3.7 V', w / 2, 180); c.font = '600 100px Arial'; c.fillText('350 mAh', w / 2, 330);
}) }));
bl.position.set(-2, 0, 7.13); bz.add(bl);

const pcbG = part('pcb', 32), pz = zup(pcbG);
new GLTFLoader().parse(buf(pcbB), '', g => {
  const drop = ['J1', 'J3', 'J4', 'J5'];
  g.scene.updateMatrixWorld(true);
  const by = new Map();
  (function walk(o) {
    if (drop.includes(o.name)) return;
    if (o.isMesh) {
      const q = o.geometry.clone().applyMatrix4(o.matrixWorld);
      for (const k of Object.keys(q.attributes)) if (k !== 'position' && k !== 'normal') q.deleteAttribute(k);
      const n = q.index ? q.toNonIndexed() : q; if (!n.attributes.normal) n.computeVertexNormals();
      const c = o.material.color, key = [c.getHexString(), o.material.metalness, o.material.roughness, o.material.opacity].join();
      if (!by.has(key)) by.set(key, { m: o.material, g: [] }); by.get(key).g.push(n);
    }
    o.children.forEach(walk);
  })(g.scene);
  const h = new T.Group(); h.scale.setScalar(1000); h.position.set(-50, 9.4, -45);
  for (const { m, g: gs } of by.values()) {
    const mm = m.clone(); mm.side = T.DoubleSide; if (m.transparent) { const silk = m.opacity > 0.86; mm.transparent = false; mm.opacity = 1; mm.depthWrite = true; mm.roughness = silk ? 0.8 : 0.42; mm.color.set(silk ? 0xf2f2ec : 0x0f5a3c); mm.polygonOffset = true; mm.polygonOffsetFactor = mm.polygonOffsetUnits = silk ? -2 : -1; } mm.roughness = Math.max(0.35, m.roughness); mm.metalness = Math.min(m.metalness, 0.8);
    const me = new T.Mesh(BU.mergeGeometries(gs), mm); me.castShadow = me.receiveShadow = true; h.add(me);
  }
  pcbG.add(h); dirty();
});
const xb = add(pz, new RoundedBoxGeometry(21, 17.8, 1, 3, 0.4), std(0x1c2023, 0.5), -9.5, 3.5, 11.6);
add(pz, new RoundedBoxGeometry(7.3, 8.9, 3.2, 5, 1.4), steel, -17.9, 3.5, 13.7);
add(pz, new RoundedBoxGeometry(6.4, 7.6, 1.9, 5, 0.9), black, -18.45, 3.5, 13.7).scale.x = 1.0;
add(pz, new RoundedBoxGeometry(11.6, 11.2, 1.8, 2, 0.3), steel, -5.6, 3.5, 13);
const xl = new T.Mesh(new T.PlaneGeometry(10.4, 5.2), new T.MeshStandardMaterial({ transparent: true, roughness: 0.6, map: text(832, 416, (c, w) => {
  c.fillStyle = '#2b3338'; c.textAlign = 'center'; c.font = '700 170px Arial'; c.fillText('XIAO', w / 2, 180); c.font = '600 96px Arial'; c.fillText('ESP32-S3', w / 2, 310);
}) }));
xl.position.set(-5.6, 3.5, 13.93); pz.add(xl);
for (const y of [-3.2, 10.2]) add(pz, new T.BoxGeometry(2, 1.4, 0.9), std(0xe8e4d8), -13.2, y, 12.5);
for (let i = 0; i < 7; i++) for (const s of [-1, 1]) add(pz, new T.BoxGeometry(1.5, 1.7, 1.06), gold, -17.1 + i * 2.54, 3.5 + s * 8.1, 11.6);
add(pz, new T.BoxGeometry(5.6, 4, 3), std(0xefeee8), 10, 5.5, 18);
wire(pz, [[9, 5.5, 19.2], [11, 4, 20], [16, 1.6, 19], [20.3, 1.2, 15], [21.1, 1.2, 9]], 0xc62f27);
wire(pz, [[11, 5.5, 19.2], [13, 3, 20], [17, -0.2, 18.6], [20.3, -0.2, 14.6], [21.1, -0.2, 9]], 0x1a1a1a);
wire(pz, [[7, -10, 11.4], [9.5, -8, 14.4], [16, -5, 13.6], [20.4, -1.6, 12], [21.1, -1.5, 9]], 0xc62f27, 0.4);
wire(pz, [[7, -12.5, 11.4], [10, -8.6, 15.6], [17, -5.6, 14.8], [20.4, -2.4, 12], [21.1, -2.3, 9]], 0x2f5fae, 0.4);

const micG = part('mic', 47), kz = zup(micG);
add(kz, cyl(7, 1.5, 64), std(0x14171a, 0.45), -9.5, 3.5, 20.15);
add(kz, new T.TorusGeometry(6.4, 0.28, 10, 64), gold, -9.5, 3.5, 20.85);
add(kz, new T.TorusGeometry(0.9, 0.3, 10, 32), gold, -9.5, 3.5, 20.9);
add(kz, cyl(0.62, 0.1), black, -9.5, 3.5, 20.93);
add(kz, new RoundedBoxGeometry(4.7, 3.8, 1, 2, 0.25), steel, -9.5, 3.5, 18.9);
for (let i = 0; i < 3; i++) for (const s of [-1, 1]) add(kz, cyl(0.75, 0.2, 20), gold, -12 + i * 2.5, 3.5 + s * 4.6, 20.85);
const mw = [], wc = [0xe0a526, 0x3c8f5a, 0x6b7a80, 0x2f6fb0, 0xc62f27, 0x1a1a1a];
for (let i = 0; i < 6; i++) { const m = new T.Mesh(new T.BufferGeometry(), std(wc[i], 0.45)); m.castShadow = true; device.add(m); mw.push(m); }
function micWires() {
  const a = parts.pcb.position.y, b = parts.mic.position.y;
  mw.forEach((m, i) => {
    const c = i % 3, s = i < 3 ? 1 : -1;
    const x0 = -3.64 + c * 2.54, y0 = i < 3 ? -8.5 : -12.25, x1 = -12 + c * 2.5, y1 = 3.5 + s * 4.6;
    const w = (x, y, z) => new T.Vector3(x, z, -y);
    const cu = new T.CatmullRomCurve3([w(x0, y0, 11.2 + a), w(x0 + 0.4, y0 + 0.6, 14 + a), w((x0 + x1) / 2 + 3.2, (y0 + y1) / 2 - 0.8, (15.5 + a + 17 + b) / 2 ), w(x1 + 0.8, y1 - 0.4, 17.6 + b), w(x1, y1, 19.4 + b)]);
    m.geometry.dispose(); m.geometry = new T.TubeGeometry(cu, 40, 0.36, 7);
  });
}

const scrG = part('screws', -34), sz = zup(scrG);
for (const [x, y] of [[17.5, 12.5], [17.5, -12.5], [-17.5, -12.5]]) {
  add(sz, cyl(1.85, 1.3, 32), steel, x, y, 0.95); add(sz, cyl(0.98, 14, 20), steel, x, y, 8.55);
  add(sz, new T.CylinderGeometry(0.85, 0.85, 0.2, 6).rotateX(Math.PI / 2), black, x, y, 0.27);
}

const strapG = part('strap', 0), tz = zup(strapG);
const rubber = std(0x262c30, 0.78);
const path = new T.CatmullRomCurve3([[23, 3.4], [27.6, -1.5], [31.8, -11], [32.6, -22], [28.6, -34], [18, -43], [0, -46.8]].map(p => new T.Vector3(0, p[0], p[1])));
function band(flip, from, to, off, wid) {
  const pr = [], w = wid / 2, h = 1.15, n = 6;
  for (const [cx, cz, a0] of [[w - 0.9, h - 0.9, 0], [-w + 0.9, h - 0.9, 90], [-w + 0.9, -h + 0.9, 180], [w - 0.9, -h + 0.9, 270]])
    for (let i = 0; i <= n; i++) { const a = (a0 + i * 90 / n) * Math.PI / 180; pr.push([cx + 0.9 * Math.cos(a), cz + 0.9 * Math.sin(a)]); }
  const N = 90, pos = [], idx = [], L = pr.length;
  for (let i = 0; i <= N; i++) {
    const t = from + (to - from) * i / N, p = path.getPointAt(t), d = path.getTangentAt(t);
    const k = Math.min(1, (N - i) / 5 + 0.55);
    for (const [x, z] of pr) { const o = z + off; pos.push(x * (i > N - 5 ? k : 1), flip * (p.y - d.z * -1 * -o), p.z + d.y * -1 * o * -1); }
  }
  for (let i = 0; i < N; i++) for (let j = 0; j < L; j++) { const a = i * L + j, b = i * L + (j + 1) % L; idx.push(a, a + L, b, b, a + L, b + L); }
  for (const s of [0, N]) for (let j = 1; j < L - 1; j++) idx.push(s * L, s * L + j, s * L + j + 1);
  const g = new T.BufferGeometry(); g.setAttribute('position', new T.Float32BufferAttribute(pos, 3)); g.setIndex(idx); g.computeVertexNormals();
  return g;
}
rubber.side = T.DoubleSide;
add(tz, band(1, 0, 1, 0, 19.6), rubber); add(tz, band(-1, 0, 0.985, 0, 19.6), rubber);
for (const s of [-1, 1]) { add(tz, new T.CylinderGeometry(1.9, 1.9, 19.6, 28).rotateZ(Math.PI / 2), rubber, 0, s * 23, 3.4); add(tz, new T.CylinderGeometry(0.6, 0.6, 23, 14).rotateZ(Math.PI / 2), steel, 0, s * 23, 3.4); }
const bk = new T.Shape(); bk.moveTo(-12.4, -6); bk.lineTo(12.4, -6); bk.lineTo(12.4, 6); bk.lineTo(-12.4, 6); bk.closePath();
const bh = new T.Path(); bh.moveTo(-10.4, -4); bh.lineTo(-10.4, 4); bh.lineTo(10.4, 4); bh.lineTo(10.4, -4); bh.closePath(); bk.holes.push(bh);
add(tz, new T.ExtrudeGeometry(bk, { depth: 1.5, bevelSize: 0.4, bevelThickness: 0.4, bevelSegments: 3 }), steel, 0, 0, -49.2);
add(tz, new RoundedBoxGeometry(1.8, 9, 1, 2, 0.4), steel, 0, 0, -48.6);

const wrist = new T.Group(); root.add(wrist);
{
  const s = new T.Shape(); s.absellipse(0, 0, 30, 21, 0, Math.PI * 2);
  const g = new T.ExtrudeGeometry(s, { depth: 420, bevelSize: 5, bevelThickness: 8, bevelSegments: 10, curveSegments: 72, bevelOffset: -5 });
  g.translate(0, 0, -210); g.rotateY(Math.PI / 2);
  const m = add(wrist, BU.toCreasedNormals(g, 0.9), std(0x59646a, 0.95), 0, -23.6, 0); m.castShadow = false;
}

const rings = [];
for (let i = 0; i < 5; i++) {
  const m = new T.Mesh(new T.TorusGeometry(1, 0.012, 8, 96).rotateX(Math.PI / 2), new T.MeshBasicMaterial({ color: 0xd0402f, transparent: true, depthWrite: false }));
  m.visible = false; device.add(m); rings.push({ m, t: -1 });
}
const buzz = [];
for (let i = 0; i < 3; i++) {
  const m = new T.Mesh(new T.TorusGeometry(1, 0.02, 8, 96).rotateX(Math.PI / 2), new T.MeshBasicMaterial({ color: 0xf0b429, transparent: true, depthWrite: false }));
  m.visible = false; device.add(m); buzz.push(m);
}

const inks = [['Petrol', 0x2c6277, 0xf0b429], ['Graphite', 0x34393d, 0xe8682c], ['White', 0xe9eae6, 0x2c6277], ['Orange', 0xe06a2b, 0x262c30], ['Lilac', 0x9a8fc4, 0xf3f1ea]];
inks.forEach(([n, a, b], i) => {
  const e = document.createElement('button'); e.title = e.ariaLabel = n + ' filament'; e.style.background = '#' + a.toString(16).padStart(6, '0'); e.ariaPressed = String(!i);
  e.onclick = () => { shellMat.color.set(a); accMat.color.set(b); cupMat.color.set(b); for (const x of $('colours').children) x.ariaPressed = String(x === e); dirty(); };
  $('colours').append(e);
});

let view = 'worn', spread = 0, spreadTo = 0, xray = 0, xrayTo = 0, fly = null;
const V = (x, y, z) => new T.Vector3(x, y, z);
const cams = {
  worn: [V(-108, 104, 142), V(0, -8, 0)], inside: [V(-60, 84, 92), V(0, 10, 0)],
  apart: [V(-178, 120, 262), V(0, 29, 0)], under: [V(-62, -88, 78), V(0, 5, 0)]
};
function setView(v, now) {
  view = v;
  for (const k of ['worn', 'inside', 'apart', 'under']) $('v-' + k).ariaPressed = String(k === v);
  $('apart').hidden = v !== 'apart';
  spreadTo = v === 'apart' ? $('spread').value / 100 : 0;
  xrayTo = v === 'inside' ? 1 : 0;
  const [p, t] = cams[v], k = Math.max(1, 1.18 / camera.aspect), q = t.clone().add(p.clone().sub(t).multiplyScalar(k));
  if (now || calm) { camera.position.copy(q); ctl.target.copy(t); if (calm) { spread = spreadTo; xray = xrayTo; } }
  else fly = { p0: camera.position.clone(), t0: ctl.target.clone(), p1: q, t1: t, k: 0 };
  dirty();
}
for (const k of ['worn', 'inside', 'apart', 'under']) $('v-' + k).onclick = () => setView(k);
$('spread').oninput = e => { spreadTo = e.target.value / 100; dirty(); };
cv.addEventListener('pointerdown', () => { fly = null; });

const marks = {
  worn: [['Sound hole', [-9.5, 22.8, -3.5], 'lid', -1, -90], ['LEARN button', [-10.4, 22.1, 11], 'button', -1, 40], ['Power switch', [8.5, 22.6, -11], 'slider', 1, -70], ['USB-C charging', [-21.7, 13.7, -3.5], 'base', -1, 0], ['20 mm strap', [8, -14, 33.4], 'strap', 1, 40]],
  inside: [['Microphone', [-9.5, 20.9, -3.5], 'mic', -1, -80], ['XIAO ESP32-S3', [-15, 12, 5], 'pcb', -1, 60], ['Own PCB v1.1', [2, 11, 14.5], 'pcb', 1, 30], ['Battery', [10, 5, 10], 'battery', 1, 90], ['Motor driver', [10, 17, 0], 'pcb', 1, -60]],
  apart: [['Button and switch cap', [8.5, 22.6, -11], 'slider', 1, 0], ['Lid with sound hole', [22, 18, 0], 'lid', 1, 0], ['INMP441 microphone', [-16.5, 20, -3.5], 'mic', -1, 0], ['XIAO ESP32-S3', [-20, 12, 5], 'pcb', -1, 24], ['PCB v1.1', [20, 10, 6], 'pcb', 1, 0], ['Battery, 350 mAh', [16, 5, 6], 'battery', 1, 0], ['Base with strap lugs', [22.5, 6, 6], 'base', 1, 0], ['Vibration motor', [-5, 0, 0], 'motor', -1, 0], ['Motor cup', [6, -1, 0], 'cup', 1, 0], ['M2 screws', [-17.5, 4, 12.5], 'screws', -1, 0]],
  under: [['Motor touches the skin', [0, -2.2, 0], 'cup', 1, -40], ['M2 screw', [17.5, 0.4, 12.5], 'screws', 1, 50], ['Spring bar', [-10, 3.4, 23], 'strap', -1, 40]]
};
const svg = document.querySelector('#labels svg'); let labs = [], labView = '';
function buildLabels() {
  labs.forEach(l => { l.e.remove(); l.l.remove(); l.c.remove(); });
  labs = marks[view].map(([t, p, g, s, dy]) => {
    const e = document.createElement('div'); e.className = 'lab'; e.textContent = t; $('labels').append(e);
    const l = document.createElementNS('http://www.w3.org/2000/svg', 'line'), c = document.createElementNS('http://www.w3.org/2000/svg', 'circle'); c.setAttribute('r', 3); svg.append(l, c);
    return { e, l, c, p: V(...p), g, s, dy, w: e.offsetWidth, h: e.offsetHeight };
  });
  labView = view;
}
function placeLabels() {
  if (labView !== view) buildLabels();
  const W = stage.clientWidth, H = stage.clientHeight, small = W < 560, moving = fly || Math.abs(spread - spreadTo) > 0.02;
  $('labels').style.opacity = moving ? 0 : 1; if (moving) return;
  const used = { '-1': [], 1: [] };
  const list = labs.map(l => { const q = l.p.clone(); parts[l.g].localToWorld(q); q.project(camera); return { l, x: (q.x + 1) / 2 * W, y: (1 - q.y) / 2 * H }; }).sort((a, b) => a.y + a.l.dy - b.y - b.l.dy);
  const reach = small ? 26 : view === 'apart' ? 90 : 120, top = small ? 48 : 90, floor = H - (small ? 104 : 78);
  for (const { l, x, y } of list) {
    const s = l.s; let lx = s > 0 ? Math.min(W - l.w - 8, x + reach) : Math.max(8, x - reach - l.w);
    let ly = Math.min(floor, Math.max(top, y + l.dy * (small ? 0.6 : 1)));
    for (const u of used[s]) if (Math.abs(u - ly) < l.h + 5) ly = u + l.h + 5;
    used[s].push(ly);
    l.e.style.transform = `translate(${lx}px,${ly - l.h / 2}px)`;
    l.l.setAttribute('x1', x); l.l.setAttribute('y1', y); l.l.setAttribute('x2', s > 0 ? lx : lx + l.w); l.l.setAttribute('y2', ly);
    l.c.setAttribute('cx', x); l.c.setAttribute('cy', y);
  }
}

const T3 = [[0, 0.5], [1, 1.5], [2, 2.5]], CYCLE = 4;
let ac = null, now = performance.now() / 1000, smoke = -1, bell = -1, state = 'Listening', since = 0, learned = false, vib = [], press = -1, longDone = false, detectAt = 0;
const heard = [];
const info = {
  Off: 'The battery is disconnected. The wristband does not react to sound.',
  Listening: 'The microphone listens for three alarm beeps and a pause.',
  Alarm: 'Smoke alarm found. It vibrates and does not stop by itself. Press LEARN once to stop it.',
  Muted: 'No vibration for 1 minute (10 seconds in this demo). If the alarm still sounds after that, it vibrates again.',
  Learning: 'One short vibration: I am listening. Ring the doorbell within 15 seconds.',
  Doorbell: 'It heard the learned doorbell and gives two short vibrations.'
};
let extra = '';
function go(s, more = '') {
  state = s; since = now; extra = more;
  $('state').dataset.s = s; $('sname').textContent = s; $('stext').textContent = more || info[s];
  $('a-power').ariaPressed = String(s !== 'Off'); $('ptext').textContent = s === 'Off' ? 'Off' : 'On'; dirty();
}
const pulses = n => { vib = Array.from({ length: n }, (_, i) => [now + i * 0.42, now + i * 0.42 + 0.22]); navigator.vibrate?.(Array.from({ length: n * 2 - 1 }, (_, i) => i % 2 ? 200 : 220)); };
function power() { if (state === 'Off') go('Listening', learned ? 'It listens for the smoke alarm and the learned doorbell.' : ''); else { vib = []; go('Off'); } detectAt = now; }
function down() { if (press < 0) { press = now; longDone = false; dirty(); } }
function up() {
  if (press < 0) return; press = -1; $('hold').style.width = 0;
  if (!longDone && state === 'Alarm') { navigator.vibrate?.(0); go('Muted'); }
  dirty();
}
function audio() { if (!$('audio').checked) return null; ac ??= new (window.AudioContext || window.webkitAudioContext)(); ac.resume(); return ac; }
function beep(f, len, vol, type = 'sine') {
  if (!$('audio').checked || !ac) return; const o = ac.createOscillator(), g = ac.createGain(), t = ac.currentTime;
  o.type = type; o.frequency.value = f; g.gain.setValueAtTime(0, t); g.gain.linearRampToValueAtTime(vol, t + 0.01); g.gain.setValueAtTime(vol, t + len - 0.02); g.gain.linearRampToValueAtTime(0, t + len); o.connect(g).connect(ac.destination); o.start(t); o.stop(t + len);
}
$('a-smoke').onclick = () => { audio(); if (smoke < 0) { smoke = now + 0.05; detectAt = now; lastBeep = -1; } else smoke = -1; $('a-smoke').ariaPressed = String(smoke >= 0); $('a-smoke').querySelector('span').textContent = smoke >= 0 ? 'Stop the sound' : 'Start the sound'; dirty(); };
$('a-bell').onclick = () => {
  audio(); bell = now; beep(660, 0.45, 0.06); setTimeout(() => beep(523, 0.7, 0.06), 460); ring(0x2f6fb0);
  setTimeout(() => {
    if (state === 'Learning') { learned = true; pulses(2); go('Listening', 'Two short vibrations: I learned it. It now listens for the smoke alarm and this doorbell.'); }
    else if (state === 'Listening') { if (learned) { pulses(2); go('Doorbell'); } else go('Listening', 'It does not know this doorbell yet. Hold LEARN for 3 seconds, then ring again.'); }
  }, 1250); dirty();
};
$('a-power').onclick = power;
const lb = $('a-learn');
lb.addEventListener('pointerdown', e => { lb.setPointerCapture(e.pointerId); down(); });
for (const t of ['pointerup', 'pointercancel']) lb.addEventListener(t, up);
lb.addEventListener('keydown', e => { if ((e.key === ' ' || e.key === 'Enter') && !e.repeat) { e.preventDefault(); down(); } });
lb.addEventListener('keyup', e => { if (e.key === ' ' || e.key === 'Enter') { e.preventDefault(); up(); } });
lb.addEventListener('contextmenu', e => e.preventDefault());

const ray = new T.Raycaster(), mp = new T.Vector2();
function pick(e) {
  const r = cv.getBoundingClientRect(); mp.set((e.clientX - r.left) / r.width * 2 - 1, 1 - (e.clientY - r.top) / r.height * 2); ray.setFromCamera(mp, camera);
  const h = ray.intersectObjects([lidG, btnG, slG, baseG], true)[0]; if (!h) return '';
  let o = h.object; while (o && o !== btnG && o !== slG) o = o.parent; return o === btnG ? 'b' : o === slG ? 's' : '';
}
cv.addEventListener('pointerdown', e => { const p = pick(e); if (p === 'b') { ctl.enabled = false; down(); } if (p === 's') power(); }, true);
addEventListener('pointerup', () => { if (!ctl.enabled) { ctl.enabled = true; up(); } });
cv.addEventListener('pointermove', e => { if (!e.buttons) cv.classList.toggle('hot', !!pick(e)); });

function ring(color) { const r = rings.reduce((a, b) => (a.t < b.t ? a : b)); r.t = now; r.m.material.color.set(color); }
let lastBeep = -1;
function logic() {
  let on = 0;
  if (smoke >= 0 && now >= smoke) {
    const e = now - smoke, c = e % CYCLE, n = Math.floor(e / CYCLE), i = T3.findIndex(([a, b]) => c >= a && c < b);
    if (i >= 0) { on = 1; const id = n * 3 + i; if (id !== lastBeep) { lastBeep = id; beep(3200, 0.5, 0.035); ring(0xd0402f); } }
    const cs = smoke + n * CYCLE;
    if (c >= 3.7 && detectAt <= cs + 0.01 && ['Listening', 'Learning', 'Doorbell'].includes(state)) { vib = []; go('Alarm'); }
  }
  if (bell >= 0 && now - bell < 1.1) on = Math.max(on, 0.6);
  heard.push([now, on, on === 1 ? 1 : 2]); while (heard.length && heard[0][0] < now - 4.2) heard.shift();
  if (press >= 0) {
    const h = now - press; $('hold').style.width = Math.min(100, h / 3 * 100) + '%';
    if (h >= 3 && !longDone) { longDone = true; if (state === 'Listening') { pulses(1); go('Learning'); } }
  }
  if (state === 'Muted' && now - since > 10) { go('Listening'); detectAt = now; }
  if (state === 'Learning' && now - since > 15) { pulses(3); go('Listening', 'Three short vibrations: it did not hear a doorbell. Hold LEARN to try again.'); }
  if (state === 'Doorbell' && now - since > 2.5) go('Listening', 'It listens for the smoke alarm and the learned doorbell.');
  return state === 'Alarm' ? 1 : vib.some(([a, b]) => now >= a && now < b) ? 0.8 : 0;
}

const hc = $('hear'), hx = hc.getContext('2d');
function drawHear() {
  const w = hc.clientWidth, h = hc.clientHeight, d = Math.min(devicePixelRatio, 2);
  if (hc.width !== Math.round(w * d)) { hc.width = Math.round(w * d); hc.height = Math.round(h * d); }
  const st = getComputedStyle(document.documentElement); hx.setTransform(d, 0, 0, d, 0, 0); hx.clearRect(0, 0, w, h);
  hx.fillStyle = st.getPropertyValue('--line'); hx.fillRect(0, h / 2 - 0.5, w, 1);
  for (let s = 0; s <= 4; s++) hx.fillRect(Math.min(w - 1, s / 4 * w), h - 6, 1, 6);
  const red = st.getPropertyValue('--alarm'), blue = st.getPropertyValue('--key');
  for (let x = 0; x < w; x += 3) {
    const t = now - 4 + x / w * 4; let a = 0, k = 2; for (let i = heard.length - 1; i >= 0; i--) if (heard[i][0] <= t) { if (t - heard[i][0] < 0.2) { a = heard[i][1]; k = heard[i][2]; } break; }
    const q = Math.floor((t * w / 4) / 3), v = 0.08 + a * (0.72 + 0.2 * Math.sin(q * 2.3)), b = v * h * 0.9;
    hx.fillStyle = a ? (k === 1 ? red : blue) : st.getPropertyValue('--soft'); hx.globalAlpha = a ? 1 : 0.4; hx.fillRect(x, (h - b) / 2, 2, b);
  }
  hx.globalAlpha = 1;
  const c = smoke >= 0 ? Math.max(0, (now - smoke) % CYCLE) : -1;
  $('found').textContent = state === 'Off' ? 'Switched off' : c < 0 ? 'No alarm' : c < 0.5 ? '0 of 3 beeps' : c < 1.5 ? '1 of 3 beeps' : c < 2.5 ? '2 of 3 beeps' : c < 3.7 ? '3 of 3, checking pause' : 'Alarm pattern';
}

let need = 3; function dirty() { need = 3; }
ctl.addEventListener('change', dirty);
function size() { const w = stage.clientWidth, h = stage.clientHeight; renderer.setSize(w, h); camera.aspect = w / h; camera.updateProjectionMatrix(); dirty(); }
new ResizeObserver(() => { const a = camera.aspect; size(); if (Math.abs(a - camera.aspect) > 0.15) setView(view, true); }).observe(stage);
const ease = k => k < 0.5 ? 4 * k ** 3 : 1 - (-2 * k + 2) ** 3 / 2;
let last = performance.now(), lastSpread = -1;
function frame(ms) {
  requestAnimationFrame(frame);
  const dt = Math.min(0.1, (ms - last) / 1000); last = ms; now = ms / 1000;
  const v = logic(); drawHear();
  if (fly) { fly.k = Math.min(1, fly.k + dt / 0.9); const e = ease(fly.k); camera.position.lerpVectors(fly.p0, fly.p1, e); ctl.target.lerpVectors(fly.t0, fly.t1, e); if (fly.k >= 1) fly = null; dirty(); }
  if (Math.abs(spread - spreadTo) > 0.001) { spread += (spreadTo - spread) * Math.min(1, dt * 6); dirty(); }
  if (Math.abs(xray - xrayTo) > 0.004) { xray += (xrayTo - xray) * Math.min(1, dt * 7); dirty(); }
  if (spread !== lastSpread) { for (const g of Object.values(parts)) g.position.y = g.userData.lift * spread; micWires(); lastSpread = spread; }
  const clear = xray > 0.02;
  if (shellMat.transparent !== clear) { shellMat.transparent = accMat.transparent = clear; shellMat.depthWrite = !clear; shellMat.needsUpdate = accMat.needsUpdate = true; }
  shellMat.opacity = 1 - xray * 0.84; accMat.opacity = 1 - xray * 0.35;
  lidG.children[0].children[0].castShadow = baseG.children[0].children[0].castShadow = !clear;
  const under = view === 'under', bare = view !== 'worn';
  wrist.visible = !bare && spread < 0.05; strapG.visible = view === 'worn' && spread < 0.05;
  const bars = under;
  if (bars) { strapG.visible = true; strapG.children[0].children.forEach(m => { m.visible = m.material === steel && m.position.z > 0; }); }
  else strapG.children[0].children.forEach(m => { m.visible = true; });
  btnG.position.y = parts.button.userData.lift * spread - (press >= 0 ? 0.55 : 0);
  slG.position.x += ((state === 'Off' ? -1 : 1) - slG.position.x) * Math.min(1, dt * 14);
  device.position.set(v && !calm ? Math.sin(ms * 0.19) * 0.35 * v : 0, v && !calm ? Math.sin(ms * 0.23 + 1) * 0.14 * v : 0, 0);
  for (const r of rings) {
    const k = (now - r.t) / 1.0; r.m.visible = r.t >= 0 && k < 1;
    if (r.m.visible) { const s = 34 * (1 - k) + 2; r.m.scale.set(s, s, s); r.m.position.set(-9.5, 24 + lidG.position.y + 26 * (1 - k), -3.5); r.m.material.opacity = Math.min(1, k * 4) * 0.8; dirty(); }
  }
  buzz.forEach((m, i) => { m.visible = v > 0; if (v) { const k = (ms / 700 + i / 3) % 1, s = 27 + k * 20; m.scale.set(s, s, s); m.position.y = 6; m.material.opacity = (1 - k) * 0.9; } });
  if (v || press >= 0 || Math.abs(slG.position.x) < 0.99) dirty();
  ctl.update();
  if (need > 0) { need--; root.updateMatrixWorld(true); renderer.render(scene, camera); placeLabels(); }
}
size(); setView('worn', true); go('Listening');
const h0 = location.hash.slice(1); if (cams[h0]) { setView(h0, true); spread = spreadTo; xray = xrayTo; }
document.fonts?.ready.then(() => { labView = ''; dirty(); });
requestAnimationFrame(frame);
