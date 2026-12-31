import assert from 'node:assert/strict';
import { readFileSync, writeFileSync } from 'node:fs';
import { spawnSync } from 'node:child_process';

const wasm = process.argv.includes('--wasm')
    ? await (await import('./build/swim.mjs')).default()
    : null;

const syntax = (line, token) =>
    `Swim error: Line ${line}: syntax error: Error. Expected a number, instead found: ${token}`;
const cases = [
    [readFileSync('source.txt', 'utf8'), '25\n17\n5\n'],
    ['print(2+3*4)', '14\n'],
    ['print((2+3)*4)', '20\n'],
    ['print(-2.5*4);print(8/2/2)', '-10\n2\n'],
    ['2+3', ''],
    ['var x = 5', ''],
    ['var x = 5;print(x)', '5\n'],
    ['print(x)', '', "Swim error: Undefined variable 'x'."],
    ['var x = 10\nvar y = 5\nvar result = x * y\nprint(result)', '50\n'],
    ['var x=3;var y=x+4;print(-y*2)', '-14\n'],
    ['print(1);print(unknown)', '1\n', "Swim error: Undefined variable 'unknown'."],
    ['var x: Double = 10\nprint(x)', '10\n'],
    ['var width: Double = 5\nvar height: Double = 4\nvar area: Double = width * height\nprint(area)', '20\n'],
    ['var x: Double = 2.5\nvar y = 4\nprint(x * y)', '10\n'],
    ['print(x)', '', "Swim error: Undefined variable 'x'."],
    ['var x: = 10', '', "Swim error: Line 1: syntax error: Expected a type name after ':'."],
    ['print(5)\nvar x: 42 = 1', '', "Swim error: Line 2: syntax error: Expected a type name after ':'."],
    ['var x: Double 10', '', "Swim error: Line 1: syntax error: Expected '=' before the variable initializer."],
    ['var x: Unchecked = 6; print(x)', '6\n'],
    ['print(1+)', '', syntax(1, ')')],
    ['print(5)\nprint(', '', syntax(2, 'EOF')],
    ['print(5)\n@', '', 'Swim error: unrecognized character: @ at line: 2'],
    ['print 5', '', "Swim error: Error. Expects a '(' after keyword: print"],
    ['', ''],
    ['print(42)', '42\n'],
];

for (const [source, output, error = null] of cases) {
    writeFileSync('build/probe.swim', source);
    const cli = spawnSync('./Swim', ['build/probe.swim'], {encoding: 'utf8'});
    assert.equal(cli.status, error ? 1 : 0, cli.stderr);
    assert.equal(cli.stdout, output, source);
    assert.equal(cli.stderr, error ? error + '\n' : '', source);
    if (wasm) assert.deepEqual(wasm.runSwim(source), {output, error}, source);
}
if (wasm) {
    for (const input of ['('.repeat(10000), '-'.repeat(10000), '1+'.repeat(10000), ' '.repeat(70000)]) {
        assert.ok(wasm.runSwim(input).error);
    }
    assert.deepEqual(wasm.runSwim('print(7)'), {output: '7\n', error: null});
}
console.log(`${cases.length} cases passed: native${wasm ? ' + WASM (including recovery checks)' : ''}`);
