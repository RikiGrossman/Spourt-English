/**
 * The optional link to the owner's "היום שלי" app (RikiGrossman/my-task): after studying, a short
 * message goes to that app's task inbox, so its English goal can be marked.
 *
 * The protocol is the one the workout app (RikiGrossman/Sport-, index.html) already uses: one
 * Firestore document per session in inbox/{code}/items, with exactly the fields text, date, note and
 * created (my-task's INBOX_RULES allow no others). The code is the secret copied from "היום שלי";
 * nothing is sent without it. Unsent messages wait on the device and go out later.
 */
import { dateKey } from './progress';

/** The Firebase project of "היום שלי". Both values are public web identifiers, not secrets. */
const PROJECT_ID = 'sport-cfddd';
const API_KEY = 'AIzaSyBcSXMgvI_d28gKkt_n-oqAiqrZLyRF2dY';
const INBOX = `https://firestore.googleapis.com/v1/projects/${PROJECT_ID}/databases/(default)/documents/inbox`;

const CODE_KEY = 'baktana-english:my-day-code:v1';
const QUEUE_KEY = 'baktana-english:my-day-queue:v1';
/** Unsent messages kept; the oldest are dropped first. */
const MAX_QUEUE = 30;

export interface InboxItem {
  id: string;
  text: string;
  /** Local day of the study, YYYY-MM-DD. */
  date: string;
  note: string;
  created: number;
}

export type StudyKind = 'lesson' | 'review' | 'call';

const KIND_HE: Record<StudyKind, string> = { lesson: 'שיעור', review: 'חזרה', call: 'שיחה באנגלית' };

/** sent: nothing is waiting; denied: the inbox rules refused it; offline / failed: will be retried. */
export type SendResult = 'sent' | 'denied' | 'offline' | 'failed';

export function isInboxCode(code: string): boolean {
  return /^[A-Za-z0-9_-]{24,100}$/.test(code);
}

function read(key: string): string {
  try {
    return localStorage.getItem(key) ?? '';
  } catch {
    return '';
  }
}

function write(key: string, value: string) {
  try {
    if (value) localStorage.setItem(key, value);
    else localStorage.removeItem(key);
  } catch {
    // No storage: the link just doesn't last.
  }
}

export const myDayCode = () => read(CODE_KEY);

export function pendingItems(): InboxItem[] {
  try {
    const list = JSON.parse(read(QUEUE_KEY) || '[]') as unknown;
    return Array.isArray(list) ? (list as InboxItem[]).filter((i) => typeof i?.id === 'string') : [];
  } catch {
    return [];
  }
}

const saveQueue = (items: InboxItem[]) => write(QUEUE_KEY, items.length ? JSON.stringify(items.slice(-MAX_QUEUE)) : '');

/** Saves the code (spaces from copying are dropped); false when it doesn't look like one. */
export function connectMyDay(code: string): boolean {
  const clean = code.replace(/\s+/g, '');
  if (!isInboxCode(clean)) return false;
  write(CODE_KEY, clean);
  return true;
}

export function disconnectMyDay() {
  write(CODE_KEY, '');
  write(QUEUE_KEY, '');
}

/**
 * The message for one study session, worded like the workout app's "עשיתי אימון · N דקות ✓". "היום שלי"
 * reads it only if it starts with "עשיתי", names English or Baktana and has a number of minutes (also 1).
 */
export function studyItem(kind: StudyKind, durationMs: number, now = Date.now()): InboxItem {
  const minutes = Math.max(1, Math.round(durationMs / 60_000));
  return {
    id: `e${now}`,
    text: `עשיתי אנגלית ב-Baktana · ${minutes} דקות ✓`,
    date: dateKey(now),
    note: `נרשם מ־Baktana English: ${KIND_HE[kind]}.`,
    created: now,
  };
}

let sending: Promise<SendResult> | null = null;

/** Sends what is waiting, oldest first. Never rejects. */
export function flushMyDay(fetcher: typeof fetch = fetch): Promise<SendResult> {
  sending ??= (async (): Promise<SendResult> => {
    for (;;) {
      const code = myDayCode();
      const item = pendingItems()[0];
      if (!isInboxCode(code) || !item) return 'sent';
      const fields = {
        text: { stringValue: item.text },
        date: { stringValue: item.date },
        note: { stringValue: item.note },
        created: { integerValue: String(item.created) },
      };
      let res: Response;
      try {
        res = await fetcher(`${INBOX}/${code}/items?documentId=${encodeURIComponent(item.id)}&key=${API_KEY}`, {
          method: 'POST',
          headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify({ fields }),
        });
      } catch {
        return 'offline';
      }
      // 409: this document is already there, from an earlier try whose answer got lost.
      if (!res.ok && res.status !== 409) return res.status === 403 ? 'denied' : 'failed';
      saveQueue(pendingItems().filter((x) => x.id !== item.id));
    }
  })().finally(() => {
    sending = null;
  });
  return sending;
}

/** Called after a lesson, a review or a call. Does nothing until a code is saved. */
export function recordStudy(kind: StudyKind, durationMs: number) {
  if (!myDayCode()) return;
  saveQueue([...pendingItems(), studyItem(kind, durationMs)]);
  void flushMyDay();
}
