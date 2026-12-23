import { beforeEach, describe, expect, it, vi } from 'vitest';
import { connectMyDay, disconnectMyDay, flushMyDay, myDayCode, pendingItems, recordStudy, studyItem } from './my-day';

const CODE = 'a'.repeat(32);
const answer = (status: number) => vi.fn(async () => new Response('{}', { status })) as unknown as typeof fetch;

beforeEach(() => {
  const data = new Map<string, string>();
  vi.stubGlobal('localStorage', {
    getItem: (k: string) => data.get(k) ?? null,
    setItem: (k: string, v: string) => void data.set(k, v),
    removeItem: (k: string) => void data.delete(k),
  });
  vi.stubGlobal(
    'fetch',
    vi.fn(async () => Promise.reject(new TypeError('offline'))),
  );
});

describe('link to "היום שלי"', () => {
  it('records nothing until a plausible code is saved', () => {
    recordStudy('lesson', 120_000);
    expect(connectMyDay('short')).toBe(false);
    expect(connectMyDay(` ${CODE.slice(0, 16)} ${CODE.slice(16)} `)).toBe(true);
    expect(myDayCode()).toBe(CODE);
    expect(pendingItems()).toEqual([]);
  });

  it('is read by the English pattern of "היום שלי", also for a single minute', () => {
    // RikiGrossman/my-task, www/index.html: the `english` entry of the inbox patterns.
    const receiver = /^\s*עשיתי(?=[\s\S]*?(?:אנגלית|english|baktana))[\s\S]*?(\d+)\s*(?:דקות|דקה|דק׳)/i;
    expect(receiver.exec(studyItem('lesson', 1_000).text)?.[1]).toBe('1');
    expect(receiver.exec(studyItem('call', 12 * 60_000).text)?.[1]).toBe('12');
  });

  it('writes the workout app’s message shape', async () => {
    const now = new Date(2026, 11, 23, 10).getTime();
    expect(studyItem('review', 10 * 60_000, now)).toEqual({
      id: `e${now}`,
      text: 'עשיתי אנגלית ב-Baktana · 10 דקות ✓',
      date: '2026-12-23',
      note: 'נרשם מ־Baktana English: חזרה.',
      created: now,
    });
    connectMyDay(CODE);
    recordStudy('call', 5_000);
    await flushMyDay(); // the automatic try (offline)
    const ok = answer(200);
    expect(await flushMyDay(ok)).toBe('sent');
    const [url, init] = vi.mocked(ok).mock.calls[0];
    expect(String(url)).toContain(`/documents/inbox/${CODE}/items?documentId=e`);
    // my-task's rules allow exactly these fields.
    expect(Object.keys(JSON.parse(String(init?.body)).fields).sort()).toEqual(['created', 'date', 'note', 'text']);
    expect(pendingItems()).toEqual([]);
  });

  it('keeps a message that did not get through, and drops it on 409', async () => {
    connectMyDay(CODE);
    recordStudy('lesson', 60_000);
    await flushMyDay();
    expect(await flushMyDay(answer(403))).toBe('denied');
    expect(pendingItems()).toHaveLength(1);
    expect(await flushMyDay(answer(409))).toBe('sent');
    expect(pendingItems()).toEqual([]);
  });

  it('forgets the code and the queue when disconnected', async () => {
    connectMyDay(CODE);
    recordStudy('lesson', 60_000);
    await flushMyDay();
    disconnectMyDay();
    expect(myDayCode()).toBe('');
    expect(pendingItems()).toEqual([]);
  });
});
