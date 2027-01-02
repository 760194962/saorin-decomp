#!/usr/bin/env node
/* Make the Switch folder on this computer with the packer page itself: the page is opened in a browser without a
 * window, given the game folder as if it had been dropped on it, and the zip it makes is unpacked.
 *
 *   node tools/pack_local.js <saorin-packer.html> <game folder> <out folder> [--ost <folder of the soundtrack CD>]
 *
 * <out folder> receives switch/saorin-nx/...; files already there with other names are left alone.
 * A NAME.org beside NAME.EXE (what the _inmm patcher leaves) is taken as the original NAME.EXE.
 * The games' own .INI files (their saves) are not given to the page, so a copy to the card never replaces saves.
 * Needs Chrome or Edge; CHROME=<path> names another one. */
'use strict';
const fs = require('fs'), path = require('path'), http = require('http'), os = require('os'), { spawn } = require('child_process');

const args = process.argv.slice(2), at = args.indexOf('--ost'), ostDir = at >= 0 ? args.splice(at, 2)[1] : null;
if (args.length !== 3) { console.error(fs.readFileSync(__filename, 'utf8').split('*/')[0].slice(22)); process.exit(2); }
const [page, game, out] = args;

function walk(dir, rel, list) {
  for (const e of fs.readdirSync(dir, { withFileTypes: true })) {
    if (e.isDirectory()) walk(path.join(dir, e.name), rel + e.name + '/', list);
    else if (e.isFile()) list.push({ path: rel + e.name, file: path.join(dir, e.name) });
  }
  return list;
}
/* the game folder: the top, and music/ and ost/ in it; nothing else is of use to the page */
let items = [];
for (const e of fs.readdirSync(game, { withFileTypes: true })) {
  const full = path.join(game, e.name);
  if (e.isFile()) items.push({ path: 'game/' + e.name, file: full });
  else if (e.isDirectory() && /^(music|ost)$/i.test(e.name)) walk(full, 'game/' + e.name + '/', items);
}
const orgs = new Map(items.filter(i => /\.org$/i.test(i.path)).map(i => [i.path.slice(0, -4).toUpperCase() + '.EXE', i.file]));
items = items.filter(i => !/\.(org|ini)$/i.test(i.path));
for (const i of items) if (orgs.has(i.path.toUpperCase())) i.file = orgs.get(i.path.toUpperCase());
const lists = { game: items, ost: ostDir ? walk(ostDir, 'ost/', []) : [] };
const all = [...lists.game, ...lists.ost];
for (const i of all) i.size = fs.statSync(i.file).size;

/* what is added to the page: it plays the part of the person */
const HARNESS = `<script>
(async () => {
  const say = t => fetch('/say', { method: 'POST', body: t });
  try {
    const lists = await (await fetch('/list')).json();
    const load = async l => Promise.all(l.map(async i => ({ path: i.path, file: new File([await (await fetch('/f/' + i.n)).blob()], i.path.split('/').pop()) })));
    await take(await load(lists.game));
    if (!pack) throw new Error($('found').textContent);
    await say($('found').textContent);
    if (lists.ost.length) { await pickOst(await load(lists.ost)); await say('音楽の部屋: ' + $('ostName').textContent); }
    HTMLAnchorElement.prototype.click = function () {
      fetch(this.href).then(r => r.blob()).then(b => fetch('/zip', { method: 'POST', body: b })).then(() => say('END ' + $('msg').textContent), e => say('ERROR ' + e.message));
    };
    $('build').click();
    for (;;) { await new Promise(r => setTimeout(r, 500)); if ($('msg').className === 'bad') throw new Error($('msg').textContent); if ($('msg').className === 'ok') break; }
  } catch (e) { say('ERROR ' + e.message); }
})();
</script>`;

function unzip(file, to) {   /* the page's zip: nothing is compressed */
  const fd = fs.openSync(file, 'r'), size = fs.fstatSync(fd).size, rd = (pos, n) => { const b = Buffer.alloc(n); fs.readSync(fd, b, 0, n, pos); return b; };
  const end = rd(size - 22, 22);
  if (end.readUInt32LE(0) !== 0x06054b50) throw new Error('not the zip of the page');
  const n = end.readUInt16LE(8), dir = rd(end.readUInt32LE(16), end.readUInt32LE(12)), done = [];
  for (let p = 0, k = 0; k < n; k++) {
    const len = dir.readUInt32LE(p + 24), nl = dir.readUInt16LE(p + 28), name = dir.toString('utf8', p + 46, p + 46 + nl), head = dir.readUInt32LE(p + 42);
    if (dir.readUInt16LE(p + 10) !== 0 || !name.startsWith('switch/saorin-nx/') || name.split('/').includes('..')) throw new Error('unexpected entry: ' + name);
    const h = rd(head, 30), data = head + 30 + h.readUInt16LE(26) + h.readUInt16LE(28), dst = path.join(to, name);
    fs.mkdirSync(path.dirname(dst), { recursive: true });
    const o = fs.openSync(dst, 'w');
    for (let q = 0; q < len; q += 1 << 24) { const b = rd(data + q, Math.min(1 << 24, len - q)); fs.writeSync(o, b); }
    fs.closeSync(o);
    done.push([name, len]);
    p += 46 + nl + dir.readUInt16LE(p + 30) + dir.readUInt16LE(p + 32);
  }
  fs.closeSync(fd);
  return done;
}

const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'saorin-pack-')), zipFile = path.join(tmp, 'saorin-nx.zip');
let browser = null;
const finish = code => {
  if (browser) browser.kill();
  server.close();
  setTimeout(() => { try { fs.rmSync(tmp, { recursive: true, force: true }); } catch { } process.exit(code); }, 1500);
};
const server = http.createServer((q, r) => {
  const body = cb => { const c = []; q.on('data', d => c.push(d)); q.on('end', () => cb(Buffer.concat(c).toString('utf8'))); };
  if (q.method === 'GET' && q.url === '/') {
    const html = fs.readFileSync(page, 'utf8');
    if (!html.includes('id="nro-saorin"')) { console.error(page + ' has no programs in it: use the saorin-packer.html of a build'); r.end(); return finish(1); }
    r.writeHead(200, { 'content-type': 'text/html; charset=utf-8' }); r.end(html.replace('</body>', HARNESS + '</body>'));
  } else if (q.method === 'GET' && q.url === '/list') {
    let n = 0; const give = l => l.map(i => ({ path: i.path, n: n++ }));
    r.writeHead(200, { 'content-type': 'application/json' }); r.end(JSON.stringify({ game: give(lists.game), ost: give(lists.ost) }));
  } else if (q.method === 'GET' && /^\/f\/\d+$/.test(q.url) && all[+q.url.slice(3)]) {
    const i = all[+q.url.slice(3)];
    r.writeHead(200, { 'content-type': 'application/octet-stream', 'content-length': i.size }); fs.createReadStream(i.file).pipe(r);
  } else if (q.method === 'POST' && q.url === '/zip') {
    q.pipe(fs.createWriteStream(zipFile)).on('finish', () => r.end('ok'));
  } else if (q.method === 'POST' && q.url === '/say') {
    body(t => {
      r.end('ok');
      if (t.startsWith('ERROR ')) { console.error(t.slice(6)); return finish(1); }
      if (!t.startsWith('END ')) return console.log(t);
      console.log(t.slice(4));
      try {
        const done = unzip(zipFile, out);
        for (const [name, len] of done) console.log(String(len).padStart(10) + '  ' + name);
        console.log(done.length + ' files, ' + done.reduce((s, d) => s + d[1], 0) + ' bytes, in ' + path.join(out, 'switch', 'saorin-nx'));
        finish(0);
      } catch (e) { console.error(e.message); finish(1); }
    });
  } else { r.writeHead(404); r.end(); }
});
server.listen(0, '127.0.0.1', () => {
  const pf = [process.env['ProgramFiles'], process.env['ProgramFiles(x86)'], process.env.LOCALAPPDATA].filter(Boolean);
  const exe = [process.env.CHROME, ...pf.flatMap(d => [d + '/Google/Chrome/Application/chrome.exe', d + '/Microsoft/Edge/Application/msedge.exe']),
    '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome', '/usr/bin/google-chrome', '/usr/bin/chromium', '/usr/bin/chromium-browser'].find(p => p && fs.existsSync(p));
  if (!exe) { console.error('no Chrome or Edge found: set CHROME=<path>'); return finish(1); }
  browser = spawn(exe, ['--headless=new', '--disable-gpu', '--no-first-run', '--user-data-dir=' + path.join(tmp, 'profile'), 'http://127.0.0.1:' + server.address().port + '/'], { stdio: 'ignore' });
  browser.on('error', e => { console.error(e.message); finish(1); });
});
setTimeout(() => { console.error('the page did not finish in 15 minutes'); finish(1); }, 900000).unref();
