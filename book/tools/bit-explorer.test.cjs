const { solve, learn, toNumber, touchedFields, connections } = require('../_extensions/bit-explorer/bit-explorer.js');
const assert = require('node:assert');
const constants = { P: 5 };
for (const e of ['(0x6u << 12) | (1u << 11)', '1u << 0', '~(0xFu << (4 * P))', '0xFF & ~0x0F | 1 << 9', '0x80000000 >> 31', '1 | 2 ^ 3 & 6 << 1', '(1u << 31) | 1', '0b101 << 2 + 1', '~0x3u & 0xFFFFFFFF'])
  assert.equal(toNumber(solve(e, { constants }).result), eval(e.replace(/\b(0x[\da-f]+|\d+)u\b/gi, '$1').replace('P', '5').replaceAll('>>', '>>>')) >>> 0, e);
let n = 0; const ops = ['|', '&', '^', '<<', '>>'];
const make = (d) => { if (!d || Math.random() < .2) return `0x${Math.floor(Math.random() * 65536).toString(16)}`; const o = ops[Math.floor(Math.random() * 5)]; return o.length === 2 ? `(${make(d - 1)} ${o} ${Math.floor(Math.random() * 16)})` : `${Math.random() < .3 ? '~' : ''}(${make(d - 1)} ${o} ${make(d - 1)})`; };
for (; n < 3000; n++) { const e = make(4), js = eval(e.replaceAll('>>', '>>>')) >>> 0; assert.equal(toNumber(solve(e).result), js, e); }
const show = (r) => r.result.slice().reverse().map(b => b ?? '?').join('');
const a = solve('GPIOB_CRL &= ~(0xFu << (4 * P))', { constants }); console.log(show(a));
const b = solve('GPIOB_CRL |= 0xBu << (4 * P)', { constants, state: { GPIOB_CRL: a.result } }); console.log(show(b));
console.log(show(solve('AFIO_MAPR = (AFIO_MAPR & ~(0x3u << 10)) | (0x2u << 10)')));
for (const bad of ['*(volatile unsigned int *)(x)', 'a & b', '(1 <<', '']) assert.throws(() => solve(bad), SyntaxError, bad);
solve('TIM3_CCMR1 = (0x6u << 12) | (1u << 11)').steps.forEach((s, i) => console.log(i + 1, s.label, '|', s.caption)); console.log('random expressions checked:', n);

const lines = (e, i) => connections(solve(e, { constants }).steps[i]).map((l) => `${l.row}:${l.from}>${l.to}${l.kind[0]}`).join(' ');
assert.equal(lines('0x6u << 12', 0), '0:1>13k 0:2>14k');
assert.equal(lines('(0x6u << 12) | (1u << 11)', 2), '1:11>11k 0:13>13k 0:14>14k');
assert.equal(lines('~(0x3u << 10)', 1), '0:10>10w 0:11>11w');
assert.equal(lines('AFIO_MAPR & ~(0x3u << 10)', 2), '1:10>10w 1:11>11w');
const arrow = solve('GPIOB->CRL |= 0x3u << 20', { state: { GPIOB_CRL: a.result } });
assert.equal(arrow.register, 'GPIOB_CRL');
assert.equal(show(arrow), '????????0011????????????????????');

const pins = learn('#define KEY0_PIN     GPIO_Pin_4\n#define BOTH (KEY0_PIN | GPIO_Pin_3) // two keys', { GPIO_Pin_3: 8, GPIO_Pin_4: 16 });
assert.equal(pins.BOTH, 24);
assert.throws(() => solve('KEY9_PIN | 1', { registers: {} }), SyntaxError);
assert.equal(solve('PORT->ODR & 1', { registers: {} }).result[1], 0);
