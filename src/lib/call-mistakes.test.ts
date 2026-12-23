import { describe, expect, it } from 'vitest';
import { PERSONAS, type Mistake } from '../../shared/call';
import { parseSummaryOutput } from '../../shared/call-prompts';
import { sanitizeSummaryRequest } from '../../shared/call-safety';
import { isItemKey, mistakeKey } from '../../shared/item-keys';
import type { CallResult } from '../components/call/CallSummary';
import { reviewCall } from './call-mistakes';
import { initialProgress } from './progress';
import { seededRng } from './random';
import { buildReview, mistakeExercise } from './review';
import { addMistakes, dirtyDelta, emptySrs, restoreMistakes, seedFromProgress, takeMistakes } from './srs';

const went: Mistake = {
  original: 'I goed to the sea',
  corrected: 'I went to the sea',
  he: 'הלכתי לים',
  explanationHe: 'עבר של go הוא went',
};

const result = (patch: Partial<CallResult> = {}): CallResult => ({
  persona: PERSONAS[0],
  durationMs: 1000,
  turns: 1,
  corrections: [],
  lines: [{ role: 'user', text: 'I goed to the sea' }],
  ...patch,
});

describe('summary request and answer', () => {
  it('needs a line of the learner and drops blocked ones', () => {
    const req = (history: unknown) => sanitizeSummaryRequest({ persona: 'friend', history });
    expect(req([{ role: 'assistant', text: 'Hi' }])).toBeNull();
    expect(req([{ role: 'user', text: 'my phone number is 050-1234567' }])).toBeNull();
    expect(req([{ role: 'user', text: 'I goed home' }])?.history).toHaveLength(1);
  });

  it('keeps three readable mistakes, without repeats or unchanged sentences', () => {
    const many = ['a', 'b', 'c', 'd'].map((x) => ({ ...went, corrected: `I went ${x}` }));
    const same = { ...went, corrected: went.original };
    expect(parseSummaryOutput(JSON.stringify({ mistakes: [same, many[0], ...many] }))).toEqual(many.slice(0, 3));
    expect(parseSummaryOutput('nonsense')).toBeNull();
  });
});

describe('reviewCall', () => {
  it('falls back to the live corrections when the summary fails', async () => {
    const { he: _he, ...correction } = went;
    const failing = () => Promise.reject(new Error('offline'));
    expect(await reviewCall(result({ corrections: [correction, correction] }), failing)).toEqual({
      mistakes: [correction],
      failed: true,
    });
  });

  it('asks nothing when the learner said nothing', async () => {
    const never = () => Promise.reject(new Error('called'));
    expect(await reviewCall(result({ turns: 0 }), never)).toEqual({ mistakes: [], failed: false });
  });
});

describe('call mistakes in the spaced review', () => {
  const now = Date.parse('2026-12-23T10:00:00Z');
  const store = addMistakes(emptySrs(), [went], now);
  const key = mistakeKey(went.corrected);

  it('are due at once, stay on the device and come back as an exercise', () => {
    expect(isItemKey(key)).toBe(true);
    expect(store.items[key]).toMatchObject({ box: 0, wrong: 1 });
    expect(dirtyDelta({ ...store, dirty: [key] })).toEqual({});
    const session = buildReview(store, initialProgress(), seededRng(1), now);
    expect(session.due).toBe(1);
    expect(session.exercises[0]).toMatchObject({ kind: 'build', prompt: went.he, itemKey: key });
  });

  it('offers the wrong word as a distractor, then typing once known', () => {
    const build = mistakeExercise(key, went, seededRng(1));
    expect(build.kind === 'build' && build.bank).toContain('goed');
    expect(mistakeExercise(key, went, seededRng(1), 3).kind).toBe('type');
    expect(mistakeExercise(key, { ...went, he: undefined }, seededRng(1)).kind).toBe('choice');
  });

  it('survive sign-out through the stash', () => {
    expect(restoreMistakes(emptySrs(), takeMistakes(store))).toMatchObject({
      items: store.items,
      mistakes: store.mistakes,
    });
  });

  it('do not stop finished lessons from being seeded later', () => {
    const progress = { ...initialProgress(), completed: { u1l1: 1 } };
    expect(Object.keys(seedFromProgress(store, progress, now).items).length).toBeGreaterThan(1);
  });
});
