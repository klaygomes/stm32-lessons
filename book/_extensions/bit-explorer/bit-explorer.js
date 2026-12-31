(() => {
  const WIDTH = 32;
  const MOTION = { duration: 900, easing: 'cubic-bezier(0.22, 1, 0.36, 1)' };
  const BIT_OPERATOR = /<<|>>|[~&|^]/;
  const MOST_LINES = 8;
  const PRECEDENCE = { '|': 1, '^': 2, '&': 3, '<<': 4, '>>': 4, '+': 5, '-': 5, '*': 6, '/': 6 };
  const ARITHMETIC = {
    '+': (a, b) => a + b,
    '-': (a, b) => a - b,
    '*': (a, b) => a * b,
    '/': (a, b) => Math.floor(a / b),
  };
  const LOGIC = {
    '|': (a, b) => (a === 1 || b === 1 ? 1 : a === 0 && b === 0 ? 0 : null),
    '&': (a, b) => (a === 0 || b === 0 ? 0 : a === 1 && b === 1 ? 1 : null),
    '^': (a, b) => (a === null || b === null ? null : a ^ b),
  };

  const toBits = (number) => Array.from({ length: WIDTH }, (_, i) => (number >>> i) & 1);
  const unknownBits = () => Array(WIDTH).fill(null);
  const toNumber = (bits) => (bits.includes(null) ? null : bits.reduce((sum, bit, i) => sum + bit * 2 ** i, 0));
  const hex = (number) => `0x${number.toString(16).toUpperCase()}`;
  const registerKey = (name) => name.replace('->', '_');
  const places = (count) => `${count} ${count === 1 ? 'place' : 'places'}`;

  function tokenize(source) {
    const pattern = /\s*(?:(0[xX][\da-fA-F]+|0[bB][01]+|\d+)[uUlL]*|([A-Za-z_]\w*(?:->\w+)?)|(<<|>>|[~&|^()*+\-/]))/y;
    const tokens = [];
    const end = source.trimEnd().length;
    while (pattern.lastIndex < end) {
      const start = pattern.lastIndex;
      const match = pattern.exec(source);
      if (!match) throw new SyntaxError(`Unexpected text at ${start}`);
      const from = start + match[0].length - match[0].trimStart().length;
      const kind = match[1] ? 'number' : match[2] ? 'name' : 'operator';
      tokens.push({ kind, text: match[1] ?? match[2] ?? match[3], start: from, end: pattern.lastIndex });
    }
    return tokens;
  }

  function parse(source) {
    const tokens = tokenize(source);
    let next = 0;
    const take = (text) => tokens[next]?.text === text && tokens[next++];

    function primary() {
      const token = tokens[next++];
      if (!token) throw new SyntaxError('Something is missing');
      if (token.text === '~') {
        const operand = primary();
        return { type: 'not', operand, start: token.start, end: operand.end };
      }
      if (token.text === '(') {
        const inner = binary(1);
        const close = take(')');
        if (!close) throw new SyntaxError('Missing )');
        return { ...inner, start: token.start, end: close.end };
      }
      if (token.kind === 'operator') throw new SyntaxError(`Unexpected ${token.text}`);
      return { type: token.kind, text: token.text, start: token.start, end: token.end };
    }

    function binary(minimum) {
      let left = primary();
      while (PRECEDENCE[tokens[next]?.text] >= minimum) {
        const operator = tokens[next++].text;
        const right = binary(PRECEDENCE[operator] + 1);
        left = { type: 'binary', operator, left, right, start: left.start, end: right.end };
      }
      return left;
    }

    const tree = binary(1);
    if (next < tokens.length) throw new SyntaxError('Unexpected extra text');
    return tree;
  }

  function shiftCaption(label, number, count, left) {
    if (count === 0) return `Moving it 0 places changes nothing. We write it this way to say which bit we mean: bit 0.`;
    if (number === 1 && left) return `Take a single 1 and slide it ${places(count)} to the left. It lands on bit ${count}.`;
    const inBinary = number === null ? '' : ` In binary, ${label.replace(/^(0[xX][\da-fA-F]+|\d+)[uUlL]+$/, '$1')} is ${number.toString(2)}.`;
    return `${inBinary} Slide it ${places(count)} to the ${left ? 'left' : 'right'}.`.trim();
  }

  const CAPTIONS = {
    '|': 'Put the two rows together. A bit is 1 if it\'s 1 in either row.',
    '&': 'Compare the two rows. A bit stays 1 only if both rows have a 1, so every 0 wipes out what was there.',
    '^': 'Compare the two rows. A bit is 1 only where they\'re different.',
  };

  function solve(source, { constants = {}, state = {}, registers } = {}) {
    const steps = [];
    const target = source.match(/^\s*([A-Z]\w*(?:->\w+)?)\s*[|&^]?=(?!=)/)?.[1];
    const holdsBits = (name) => !registers || name === target || name.includes('->') || registerKey(name) in registers || registerKey(name) in state;
    const labelOf = (node) => source.slice(node.start, node.end).replace(/^\((.*)\)$/, (whole, inner) => {
      let depth = 0;
      for (const character of inner) {
        depth += character === '(' ? 1 : character === ')' ? -1 : 0;
        if (depth < 0) return whole;
      }
      return inner;
    });

    function visit(node) {
      if (node.type === 'number') return toBits(Number(node.text));
      if (node.type === 'name') {
        if (node.text in constants) return toBits(constants[node.text]);
        if (!/^[A-Z][A-Z0-9_]*(->[A-Z][A-Z0-9_]*)?$/.test(node.text) || !holdsBits(node.text)) throw new SyntaxError(`Unknown name ${node.text}`);
        return state[registerKey(node.text)] ?? unknownBits();
      }
      if (node.type === 'not') {
        const operand = visit(node.operand);
        const result = operand.map((bit) => (bit === null ? null : 1 - bit));
        steps.push({
          kind: 'not', start: node.start, end: node.end, result, label: labelOf(node),
          rows: [{ label: labelOf(node.operand), bits: operand }],
          caption: 'Flip every bit: each 0 becomes 1, and each 1 becomes 0.',
        });
        return result;
      }
      const left = visit(node.left);
      const right = visit(node.right);
      const { operator } = node;
      const base = { start: node.start, end: node.end, label: labelOf(node) };
      if (operator in ARITHMETIC) {
        const [a, b] = [toNumber(left), toNumber(right)];
        if (a === null || b === null) throw new SyntaxError('Cannot calculate with unknown bits');
        const value = ARITHMETIC[operator](a, b);
        const names = [node.left, node.right].filter((side) => side.type === 'name').map((side) => `${side.text} is ${constants[side.text]}`);
        steps.push({ ...base, kind: 'arithmetic', rows: [], caption: `${names.length ? `${names.join(' and ')}, so ` : ''}${a} ${operator === '*' ? '×' : operator} ${b} = ${value}.` });
        return toBits(value);
      }
      if (operator === '<<' || operator === '>>') {
        const count = toNumber(right);
        if (count === null || count >= WIDTH) throw new SyntaxError('Cannot shift by that');
        const isLeft = operator === '<<';
        const result = left.map((_, i) => left[isLeft ? i - count : i + count] ?? 0);
        left.forEach((bit, i) => {
          const target = isLeft ? i + count : i - count;
          if (bit === null && target >= 0 && target < WIDTH) result[target] = null;
        });
        const label = labelOf(node.left);
        steps.push({ ...base, kind: 'shift', by: isLeft ? count : -count, result, rows: [{ label, bits: left }], caption: shiftCaption(label, toNumber(left), count, isLeft) });
        return result;
      }
      const result = left.map((bit, i) => LOGIC[operator](bit, right[i]));
      const hasUnknown = [...left, ...right].includes(null);
      steps.push({
        ...base, kind: 'logic', operator, result,
        rows: [{ label: labelOf(node.left), bits: left }, { label: labelOf(node.right), bits: right }],
        caption: CAPTIONS[operator] + (hasUnknown ? ' A ? is a bit that was already in the register, and we leave it alone.' : ''),
      });
      return result;
    }

    const assignment = source.match(/^\s*([A-Z][A-Z0-9_]*(?:->[A-Z][A-Z0-9_]*)?)\s*([|&^]?)=(?!=)\s*/);
    if (!assignment) return { steps, result: visit(parse(source)) };

    const [prefix, register, operator] = assignment;
    const before = state[registerKey(register)] ?? unknownBits();
    const padded = ' '.repeat(prefix.length) + source.slice(prefix.length);
    const value = visit(parse(padded));
    let result = value;
    if (operator) {
      result = before.map((bit, i) => LOGIC[operator](bit, value[i]));
      steps.push({
        kind: 'logic', operator, start: 0, end: source.length, result, label: `${register}, after`,
        rows: [{ label: `${register}, before`, bits: before }, { label: source.slice(prefix.length).trim(), bits: value }],
        caption: `${operator}= changes the register it starts from. ${CAPTIONS[operator]}${before.includes(null) ? ' A ? is a bit that was already in the register, and we leave it alone.' : ''}`,
      });
    }
    const number = toNumber(result);
    steps.push({
      kind: 'assign', register, before, result, start: 0, end: source.length, label: register, rows: [],
      caption: number === null ? `And that's what ${register} holds now:` : `So ${register} gets ${hex(number)}:`,
    });
    return { steps, result, register: registerKey(register) };
  }

  function connections(step) {
    const result = step.result;
    const all = result.map((_, bit) => bit);
    if (step.kind === 'shift') {
      const bits = step.rows[0].bits;
      return all.filter((bit) => bits[bit] === 1 && result[bit + step.by] === 1).map((bit) => ({ row: 0, from: bit, to: bit + step.by, kind: 'kept' }));
    }
    if (step.kind === 'not') {
      const [ones, zeros] = [1, 0].map((value) => all.filter((bit) => step.rows[0].bits[bit] === value));
      const few = ones.length && ones.length <= zeros.length ? ones : zeros;
      return few.length > MOST_LINES ? [] : few.map((bit) => ({ row: 0, from: bit, to: bit, kind: result[bit] ? 'kept' : 'wiped' }));
    }
    if (step.kind !== 'logic') return [];
    const rowsWith = (bit, value) => step.rows.flatMap((row, index) => (row.bits[bit] === value ? [index] : []));
    const kept = all.filter((bit) => result[bit] === 1).flatMap((bit) => rowsWith(bit, 1).map((row) => ({ row, from: bit, to: bit, kind: 'kept' })));
    if (step.operator !== '&') return kept;
    const wiped = all.filter((bit) => result[bit] === 0 && step.rows.some((row) => row.bits[bit] !== 0)).flatMap((bit) => rowsWith(bit, 0).map((row) => ({ row, from: bit, to: bit, kind: 'wiped' })));
    return [...(kept.length > 2 * MOST_LINES ? [] : kept), ...(wiped.length > MOST_LINES ? [] : wiped)];
  }

  function touchedFields(step, registers) {
    const known = !step.result.includes(null);
    return (registers[registerKey(step.register)]?.fields ?? []).flatMap((field) => {
      const [low, high = low] = String(field.bits).split('-').map(Number);
      const bits = step.result.slice(low, high + 1);
      const changed = bits.some((bit, i) => bit !== step.before[low + i]);
      if (known ? !bits.includes(1) : !changed) return [];
      const value = bits.map((bit) => bit ?? '?').reverse().join('');
      return [{ name: field.name, low, high, value, meaning: field.values?.[value] ?? field.means ?? '' }];
    });
  }

  function learn(code, given) {
    const constants = { ...given };
    const defines = [...code.matchAll(/^[ \t]*#define[ \t]+(\w+)[ \t]+(.+?)[ \t]*(?:\/\/.*|\/\*.*)?$/gm)];
    const valueOf = (text) => {
      try {
        return toNumber(solve(text.replace(/\(uint\d+_t\)/g, ''), { constants, registers: {} }).result);
      } catch (error) {
        if (error instanceof SyntaxError) return null;
        throw error;
      }
    };
    for (let pass = 0; pass < 3; pass++) {
      for (const [, name, text] of defines) {
        const value = valueOf(text);
        if (value !== null) constants[name] = value;
      }
    }
    return constants;
  }

  if (typeof module !== 'undefined') {
    module.exports = { solve, learn, toNumber, touchedFields, connections };
    return;
  }

  const element = (tag, className, text) => {
    const node = document.createElement(tag);
    if (className) node.className = className;
    if (text !== undefined) node.textContent = text;
    return node;
  };
  const calm = () => matchMedia('(prefers-reduced-motion: reduce)').matches;

  function bitRow(label, bits, width, className = '') {
    const row = element('div', `bits-row ${className}`);
    row.append(element('div', 'bits-label', label));
    const cells = element('div', `bits-cells bits-${width}`);
    cells.setAttribute('role', 'img');
    cells.setAttribute('aria-label', bits.slice(0, width).map((bit) => bit ?? '?').reverse().join(''));
    for (let i = width - 1; i >= 0; i--) {
      const kind = bits[i] === null ? 'unknown' : bits[i] ? 'one' : 'zero';
      const cell = element('span', `bit bit-${kind}`, bits[i] ?? '?');
      cell.dataset.bit = i;
      cells.append(cell);
    }
    row.append(cells);
    return row;
  }

  function offsetFrom(source, target) {
    const from = source.getBoundingClientRect();
    const to = target.getBoundingClientRect();
    return `translate(${from.x - to.x}px, ${from.y - to.y}px)`;
  }

  function slide(step, sources, results) {
    results.forEach((cell, bit) => {
      const source = sources[0].get(bit - step.by);
      if (!source || !cell.classList.contains('bit-one')) return;
      const [, x, y] = offsetFrom(source, cell).match(/\((.*)px, (.*)px\)/);
      cell.animate([{ transform: `translate(${x}px, ${y}px)` }, { transform: `translate(${x}px, 0)`, offset: 0.3 }, { transform: 'none' }], MOTION);
    });
  }

  function morph(sources, results, resultRow) {
    results.forEach((cell, bit) => {
      cell.animate([{ opacity: 0 }, { opacity: 0, offset: 0.45 }, { opacity: 1 }], MOTION);
      for (const row of sources) {
        const source = row.get(bit);
        const ghost = source.cloneNode(true);
        ghost.classList.add('bit-ghost');
        ghost.removeAttribute('data-bit');
        ghost.style.width = `${source.offsetWidth}px`;
        resultRow.append(ghost);
        const start = offsetFrom(source, ghost);
        const end = offsetFrom(cell, ghost);
        ghost.animate([{ transform: start, opacity: 1 }, { transform: end, opacity: 1, offset: 0.55 }, { transform: end, opacity: 0 }], { ...MOTION, fill: 'forwards' })
          .finished.then(() => ghost.remove(), () => ghost.remove());
      }
    });
  }

  function svgElement(tag, attributes) {
    const node = document.createElementNS('http://www.w3.org/2000/svg', tag);
    Object.entries(attributes).forEach(([name, value]) => node.setAttribute(name, value));
    return node;
  }

  function drawLines(step, view, sources, results, moving) {
    const lines = connections(step);
    if (!lines.length) return;
    const origin = view.getBoundingClientRect();
    const anchor = (cell, edge) => {
      const box = cell.getBoundingClientRect();
      return [box.x + box.width / 2 - origin.x, box[edge] - origin.y];
    };
    const svg = svgElement('svg', { class: 'bits-lines', width: origin.width, height: origin.height, 'aria-hidden': 'true' });
    const paths = lines.map((line) => {
      const [x1, y1] = anchor(sources[line.row].get(line.from), 'bottom');
      const [x2, y2] = anchor(results.get(line.to), 'top');
      const bend = (y2 - y1) / 2;
      const path = svgElement('path', { class: `line-${line.kind}`, d: `M${x1} ${y1}C${x1} ${y1 + bend} ${x2} ${y2 - bend} ${x2} ${y2}` });
      svg.append(path);
      return path;
    });
    view.prepend(svg);
    if (step.kind === 'shift' && step.by) {
      const middle = paths[0].getPointAtLength(paths[0].getTotalLength() / 2);
      const count = Math.abs(step.by);
      const badge = element('span', 'bits-distance', `${step.by > 0 ? '←' : '→'} ${places(count)}`);
      badge.style.left = `${middle.x}px`;
      badge.style.top = `${middle.y}px`;
      view.append(badge);
    }
    if (moving) svg.animate([{ clipPath: 'inset(0 0 100% 0)' }, { clipPath: 'inset(0)' }], MOTION);
  }

  function animate(step, view, moving) {
    if (!step.rows.length) return;
    const cellsOf = (row) => new Map([...row.querySelectorAll('[data-bit]')].map((cell) => [Number(cell.dataset.bit), cell]));
    const sources = [...view.querySelectorAll('.bits-row:not(.bits-result)')].map(cellsOf);
    const resultRow = view.querySelector('.bits-result');
    const results = cellsOf(resultRow);
    drawLines(step, view, sources, results, moving);
    if (!moving) return;
    if (step.kind === 'shift') slide(step, sources, results);
    else morph(sources, results, resultRow);
  }

  class Explorer {
    constructor(source, solution, registers) {
      Object.assign(this, { source, registers, steps: solution.steps, index: 0 });
      const everything = this.steps.flatMap((step) => [...step.rows.map((row) => row.bits), step.result ?? []]);
      this.width = everything.every((bits) => bits.slice(16).every((bit) => bit === 0)) ? 16 : 32;
      this.root = element('div', 'bit-explorer');
      this.code = element('div', 'bits-source');
      this.caption = element('p', 'bits-caption');
      this.caption.setAttribute('aria-live', 'polite');
      this.view = element('div', 'bits-view');
      this.controls = element('div', 'bits-controls');
      this.back = this.button('Back', () => this.move(-1));
      this.forward = this.button('Next', () => this.move(1));
      this.position = element('span', 'bits-position');
      this.controls.append(this.back, this.forward, this.position);
      this.root.append(this.code, this.caption, this.view, this.controls);
      this.draw();
    }

    button(text, action) {
      const button = element('button', '', text);
      button.type = 'button';
      button.addEventListener('click', action);
      return button;
    }

    reserveHeight() {
      this.view.style.minHeight = '';
      const heights = this.steps.map((_, index) => {
        this.index = index;
        this.draw(false);
        return this.root.offsetHeight - this.view.offsetHeight + this.view.scrollHeight;
      });
      this.root.style.minHeight = `${Math.max(...heights)}px`;
      this.index = 0;
    }

    move(amount) {
      this.index = Math.max(0, Math.min(this.steps.length - 1, this.index + amount));
      this.draw();
    }

    draw(moving = true) {
      const step = this.steps[this.index];
      const active = element('mark', '', this.source.slice(step.start, step.end));
      this.code.replaceChildren(this.source.slice(0, step.start), active, this.source.slice(step.end));
      this.caption.textContent = step.caption;
      this.view.className = `bits-view bits-view-${step.kind}`;
      this.view.replaceChildren(...step.rows.map((row) => bitRow(row.label, row.bits, this.width)));
      if (step.result) this.view.append(bitRow(step.kind === 'assign' ? step.register : step.label, step.result, this.width, 'bits-result'));
      if (step.kind === 'assign') this.view.append(this.meaning(step));
      this.back.disabled = this.index === 0;
      this.forward.disabled = this.index === this.steps.length - 1;
      this.position.textContent = `${this.index + 1} of ${this.steps.length}`;
      if (this.root.isConnected) animate(step, this.view, moving && !calm());
    }

    meaning(step) {
      const list = element('ul', 'bits-meaning');
      for (const field of touchedFields(step, this.registers)) {
        const item = element('li');
        const where = field.low === field.high ? `bit ${field.low}` : `bits ${field.high} to ${field.low}`;
        item.append(element('strong', '', `${field.name} = ${field.value}`), ` (${where}): ${field.meaning}`);
        list.append(item);
        for (let i = field.low; i <= field.high; i++) this.view.querySelector(`.bits-result [data-bit="${i}"]`)?.classList.add('bit-named');
      }
      const { manual } = this.registers[registerKey(step.register)] ?? {};
      if (manual) {
        const link = element('a', 'manual-link', `ST's manual, page ${manual.page}`);
        Object.assign(link, { href: manual.url, target: '_blank', title: manual.title });
        const item = element('li');
        item.append(link);
        list.append(item);
      }
      return list;
    }
  }

  function wrap(container, start, end) {
    const locate = (offset) => {
      const walker = document.createTreeWalker(container, NodeFilter.SHOW_TEXT);
      let passed = 0;
      while (walker.nextNode()) {
        const { length } = walker.currentNode;
        if (offset <= passed + length) return [walker.currentNode, offset - passed];
        passed += length;
      }
      return null;
    };
    const range = document.createRange();
    range.setStart(...locate(start));
    range.setEnd(...locate(end));
    const holder = element('span', 'bits-trigger');
    holder.append(range.extractContents());
    range.insertNode(holder);
    return holder;
  }

  function attach(trigger, prepare, registers) {
    let explorer;
    trigger.tabIndex = 0;
    trigger.setAttribute('role', 'button');
    const popup = window.tippy(trigger, {
      theme: 'bits', trigger: 'mouseenter focus click', interactive: true, appendTo: document.body,
      placement: 'bottom-start', maxWidth: 'min(40rem, calc(100vw - 1rem))', delay: [180, 250], interactiveBorder: 12,
      onShow(instance) {
        const found = prepare();
        if (!found) return false;
        explorer = new Explorer(found.source, found.solution, registers);
        instance.setContent(explorer.root);
      },
      onMount(instance) {
        explorer.reserveHeight();
        instance.popperInstance.forceUpdate();
        explorer.draw();
      },
    });
    trigger.addEventListener('keydown', (event) => {
      if (event.key === 'Escape') popup.hide();
      if (event.key !== 'ArrowRight' && event.key !== 'ArrowLeft') return;
      event.preventDefault();
      explorer?.move(event.key === 'ArrowRight' ? 1 : -1);
    });
  }

  function statementFrom(lines, first) {
    if (!/^\s*[A-Z][A-Z0-9_]*(?:->[A-Z][A-Z0-9_]*)?\s*[|&^]?=(?!=)[^;]*$/.test(lines[first].textContent)) return [lines[first]];
    const last = lines.findIndex((line, i) => i > first && /;/.test(line.textContent));
    return last < 0 ? [lines[first]] : lines.slice(first, last + 1);
  }

  function wrapLines(lines, { start, end }) {
    let offset = 0;
    return lines.flatMap((line) => {
      const text = line.textContent;
      const from = Math.max(start - offset, text.length - text.trimStart().length);
      const to = Math.min(end - offset, text.length);
      offset += text.length + 1;
      return from < to ? [wrap(line, from, to)] : [];
    });
  }

  const liveSource = (element) => [...element.children].map((line) => line.textContent).join('\n') || element.textContent;

  function groupsIn(text) {
    const groups = [];
    const open = [];
    [...text].forEach((character, i) => {
      if (character === '(') open.push(i);
      if (character === ')' && open.length) groups.push([open.pop(), i + 1]);
    });
    return groups.sort((a, b) => b[1] - b[0] - (a[1] - a[0]));
  }

  function findExpression(text, options) {
    const attempt = (start, end) => {
      const source = text.slice(start, end);
      if (!BIT_OPERATOR.test(source)) return null;
      try {
        const solution = solve(source, options);
        return solution.steps.length ? { start, end, source, solution } : null;
      } catch (error) {
        if (error instanceof SyntaxError) return null;
        throw error;
      }
    };
    const statement = text.match(/^(\s*)([A-Z][A-Z0-9_]*(?:->[A-Z][A-Z0-9_]*)?\s*[|&^]?=(?!=)[^;]*);/);
    if (statement) {
      const start = statement[1].length;
      const found = attempt(start, start + statement[2].trimEnd().length);
      if (found) return found;
    }
    const value = text.match(/^([^=]*[^=!<>|&^+\-*/]=\s*)([^=;][^;]*);/);
    if (value) {
      const found = attempt(value[1].length, value[1].length + value[2].trimEnd().length);
      if (found) return found;
    }
    for (const [start, end] of groupsIn(text)) {
      const found = attempt(start, end);
      if (found) return found;
    }
    return null;
  }

  function start() {
    if (!window.tippy) return;
    const { registers = {}, constants: given = {} } = JSON.parse(document.getElementById('bit-registers')?.textContent || '{}');
    const blocks = [...document.querySelectorAll('main pre > code.sourceCode')];
    const known = Object.fromEntries(Object.entries(given).map(([name, value]) => [name, Number(value)]));
    const constants = learn(blocks.map((block) => block.textContent).join('\n'), known);
    for (const block of blocks) {
      const state = {};
      const lines = [...block.querySelectorAll(':scope > span')];
      for (let first = 0; first < lines.length; first++) {
        const group = statementFrom(lines, first);
        const text = group.map((line) => line.textContent).join('\n');
        if (/\b(if|else|for|while|do|switch|case|return)\b/.test(text)) Object.keys(state).forEach((name) => delete state[name]);
        const found = findExpression(text, { constants, registers, state: { ...state } });
        if (!found) continue;
        if (found.solution.register) state[found.solution.register] = found.solution.result;
        wrapLines(group, found).forEach((trigger) => attach(trigger, () => found, registers));
        first += group.length - 1;
      }
    }
    for (const live of document.querySelectorAll('main .bits-live')) {
      live.classList.add('bits-trigger');
      attach(live, () => findExpression(liveSource(live), { constants, registers }), registers);
    }
    for (const code of document.querySelectorAll('main p code:not(.term), main li code:not(.term)')) {
      const text = code.textContent;
      const found = findExpression(text, { constants, registers });
      if (found) attach(wrap(code, found.start, found.end), () => found, registers);
    }
  }

  if (document.readyState === 'loading') document.addEventListener('DOMContentLoaded', start);
  else start();
})();
