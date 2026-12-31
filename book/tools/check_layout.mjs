import { spawn } from 'node:child_process';
import { existsSync, mkdtempSync, readdirSync, readFileSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join, resolve } from 'node:path';
import { pathToFileURL } from 'node:url';

const BOOK = process.cwd();
const SITE = process.argv[2] ? resolve(process.argv[2]) : join(BOOK, '_book');
const CHROME = [process.env.CHROME, '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome', '/usr/bin/google-chrome', '/usr/bin/chromium'].find((path) => path && existsSync(path));
const SCREENS = { wide: 1920, desktop: 1280, phone: 375 };
const TABS_PER_SCREEN = 3;
const MOST_OFF_CENTER = 40;

const chapters = readdirSync(join(BOOK, 'chapters'))
  .filter((name) => name.endsWith('.qmd') && !readFileSync(join(BOOK, 'chapters', name), 'utf8').includes('## Not written yet'))
  .map((name) => `chapters/${name.replace('.qmd', '.html')}`);
const pages = ['index.html', 'credits.html', ...chapters];

function measure() {
  const main = document.querySelector('main.content');
  const practice = '#before-you-go-on-take-a-guess, #before-you-run-it-take-a-guess, #can-you-spot-the-bug, #your-turn';
  const edges = { left: {}, right: {} };
  const styles = {};
  const note = (group, key, name) => { (group[key] ??= []).push(name); };
  for (const section of [main, ...main.querySelectorAll(':scope section')]) {
    if (section.closest(practice)) continue;
    for (const element of section.children) {
      if (element.matches('section, header, nav, script, style, h1, h2, h3') || !element.offsetWidth) continue;
      const box = element.getBoundingClientRect();
      const name = element.tagName.toLowerCase() + (element.classList[0] ? `.${element.classList[0]}` : '');
      note(edges.right, Math.round(box.right), name);
      if (!element.matches('.mascot')) note(edges.left, Math.round(box.left), name);
      if (element.matches('p') && !element.closest('#what-we-changed-from-the-original')) {
        const { color, fontFamily, fontSize } = getComputedStyle(element);
        const level = element === main.querySelector(':scope > p') ? 'lead' : 'story';
        note(styles, `${level}: ${fontSize} ${fontFamily.split(',')[0]} ${color}`, element.textContent.slice(0, 40));
      }
    }
  }
  const unstyled = [...main.querySelectorAll('.lab svg :is(path, rect, circle, text)')]
    .filter((shape) => shape.getClientRects().length && getComputedStyle(shape).fill === 'rgb(0, 0, 0)')
    .map((shape) => `${shape.closest('.lab').tagName.toLowerCase()} ${shape.tagName}`);
  const empty = [...main.querySelectorAll('.lab')]
    .filter((lab) => {
      const texts = [...lab.querySelectorAll('[data-shown]')];
      return texts.length > 0 && texts.every((text) => !text.textContent.trim());
    })
    .map((lab) => lab.tagName.toLowerCase());
  const light = (color) => {
    const [red, green, blue] = color.match(/[\d.]+/g).map((part) => {
      const share = Number(part) / 255;
      return share <= 0.03928 ? share / 12.92 : ((share + 0.055) / 1.055) ** 2.4;
    });
    return 0.2126 * red + 0.7152 * green + 0.0722 * blue;
  };
  const isBehind = (shape, text) => {
    const [outer, inner, style] = [shape.getBoundingClientRect(), text.getBoundingClientRect(), getComputedStyle(shape)];
    const [x, y] = [inner.x + inner.width / 2, inner.y + inner.height / 2];
    return Boolean(shape.compareDocumentPosition(text) & Node.DOCUMENT_POSITION_FOLLOWING)
      && outer.x <= x && outer.right >= x && outer.y <= y && outer.bottom >= y
      && /^rgb\(/.test(style.fill) && Number(style.opacity) * Number(style.fillOpacity) > 0.6;
  };
  const faint = [...main.querySelectorAll('.lab svg text')]
    .filter((text) => text.textContent.trim() && text.getClientRects().length)
    .filter((text) => {
      const shape = [...text.closest('svg').querySelectorAll('rect, circle')].filter((one) => isBehind(one, text)).at(-1);
      const levels = [light(getComputedStyle(text).fill), shape ? light(getComputedStyle(shape).fill) : 1];
      return (Math.max(...levels) + 0.05) / (Math.min(...levels) + 0.05) < 3;
    })
    .map((text) => `${text.closest('.lab').tagName.toLowerCase()} "${text.textContent.trim()}"`);
  for (const pin of main.querySelectorAll('.note-pin')) {
    const { color, backgroundColor } = getComputedStyle(pin);
    const levels = [light(color), light(backgroundColor)];
    if ((Math.max(...levels) + 0.05) / (Math.min(...levels) + 0.05) < 4.5) faint.push(`code note ${pin.dataset.number}`);
  }
  const banner = document.querySelector('.quarto-title-banner');
  const picture = getComputedStyle(banner, '::before');
  const frame = banner.getBoundingClientRect();
  const pictureBox = { left: frame.right - parseFloat(picture.right) - parseFloat(picture.width), top: frame.bottom - parseFloat(picture.bottom) - parseFloat(picture.height) };
  const words = document.createRange();
  const covered = [...banner.querySelectorAll('h1, .description')].filter((element) => {
    words.selectNodeContents(element);
    return [...words.getClientRects()].some((line) => line.width && line.right > pictureBox.left && line.bottom > pictureBox.top);
  }).map((element) => element.textContent.trim().slice(0, 40));
  const offCenter = Math.round(Math.abs(main.getBoundingClientRect().left + main.offsetWidth / 2 - innerWidth / 2));
  return { edges, styles, unstyled, empty, faint, covered, offCenter, width: innerWidth };
}

async function connect(port) {
  for (let attempt = 0; attempt < 200; attempt++) {
    try {
      const { webSocketDebuggerUrl } = await (await fetch(`http://127.0.0.1:${port}/json/version`)).json();
      const socket = new WebSocket(webSocketDebuggerUrl);
      await new Promise((done) => { socket.onopen = done; });
      return socket;
    } catch {
      await new Promise((done) => setTimeout(done, 200));
    }
  }
  throw new Error('Chrome did not start');
}

if (!CHROME) {
  console.log('Layout NOT checked: set CHROME to the path of Chrome or Chromium.');
  process.exit(0);
}

const profile = mkdtempSync(join(tmpdir(), 'layout-'));
const port = 9400 + (process.pid % 500);
const chrome = spawn(CHROME, ['--headless=new', `--remote-debugging-port=${port}`, `--user-data-dir=${profile}`, '--allow-file-access-from-files', 'about:blank'], { stdio: 'ignore' });
const problems = [];
const storyStyles = Object.fromEntries(Object.keys(SCREENS).map((screen) => [screen, {}]));
try {
  const socket = await connect(port);
  const waiting = new Map();
  const listeners = new Set();
  let id = 0;
  socket.onmessage = ({ data }) => {
    const message = JSON.parse(data);
    if (message.id) waiting.get(message.id)(message.result ?? {});
    else listeners.forEach((listener) => listener(message));
  };
  const send = (method, params = {}, sessionId) => new Promise((done) => {
    waiting.set(++id, done);
    socket.send(JSON.stringify({ id, method, params, sessionId }));
  });

  async function check(page, screen) {
    const { targetId } = await send('Target.createTarget', { url: 'about:blank' });
    const { sessionId } = await send('Target.attachToTarget', { targetId, flatten: true });
    const where = `${page} (${screen})`;
    const loaded = new Promise((done) => {
      listeners.add((message) => {
        if (message.sessionId !== sessionId) return;
        if (message.method === 'Page.loadEventFired') done();
        if (message.method === 'Runtime.exceptionThrown') problems.push(`${where}: script error: ${message.params.exceptionDetails.exception?.description?.split('\n')[0]}`);
      });
    });
    await send('Page.enable', {}, sessionId);
    await send('Runtime.enable', {}, sessionId);
    await send('Emulation.setDeviceMetricsOverride', { width: SCREENS[screen], height: 900, deviceScaleFactor: 1, mobile: screen === 'phone' }, sessionId);
    await send('Page.navigate', { url: pathToFileURL(join(SITE, page)).href }, sessionId);
    await loaded;
    const { result } = await send('Runtime.evaluate', { expression: `document.fonts.ready.then(() => (${measure})())`, awaitPromise: true, returnByValue: true }, sessionId);
    const { edges, styles, unstyled, empty, faint, covered, offCenter, width } = result.value;
    if (covered.length) problems.push(`${where}: the romanesco covers "${covered.join('", "')}"`);
    if (screen === 'wide' && offCenter > MOST_OFF_CENTER) problems.push(`${where}: the text is ${offCenter} px away from the middle`);
    if (empty.length) problems.push(`${where}: this diagram shows nothing: ${empty.join(', ')}`);
    if (faint.length) problems.push(`${where}: this text is hard to read: ${faint.join(", ")}`);
    if (unstyled.length) problems.push(`${where}: drawn in plain black, so a style is missing: ${[...new Set(unstyled)].join(', ')}`);
    if (width > SCREENS[screen]) problems.push(`${where}: wider than the screen, ${width} instead of ${SCREENS[screen]} px`);
    for (const [side, groups] of Object.entries(edges)) {
      const sorted = Object.entries(groups).sort((a, b) => b[1].length - a[1].length);
      for (const [position, names] of sorted.slice(1)) problems.push(`${where}: ${[...new Set(names)].join(', ')} ends at ${side} ${position}, the column at ${sorted[0][0]}`);
    }
    for (const [style, texts] of Object.entries(styles)) (storyStyles[screen][style] ??= []).push(`${page}: "${texts[0]}"`);
    await send('Target.closeTarget', { targetId });
  }

  await Promise.all(Object.keys(SCREENS).map(async (screen) => {
    const waitingPages = [...pages];
    await Promise.all(Array.from({ length: TABS_PER_SCREEN }, async () => {
      while (waitingPages.length) await check(waitingPages.shift(), screen);
    }));
  }));
  for (const [screen, styles] of Object.entries(storyStyles)) {
    for (const level of ['lead', 'story']) {
      const variants = Object.entries(styles).filter(([style]) => style.startsWith(level)).sort((a, b) => b[1].length - a[1].length);
      for (const [style, examples] of variants.slice(1)) problems.push(`${screen}: ${style} differs from ${variants[0][0]}, in ${examples[0]}`);
    }
  }
  socket.close();
} finally {
  chrome.kill();
  await new Promise((done) => { chrome.once('exit', done); setTimeout(done, 1500); });
  rmSync(profile, { recursive: true, force: true, maxRetries: 5 });
}
console.log(problems.join('\n') || `Layout is consistent on ${pages.length} pages, wide, desktop, and phone.`);
process.exit(problems.length ? 1 : 0);
