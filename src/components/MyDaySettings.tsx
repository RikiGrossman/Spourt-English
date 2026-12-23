import { useState, type FormEvent } from 'react';
import { connectMyDay, disconnectMyDay, flushMyDay, myDayCode, pendingItems, type SendResult } from '../lib/my-day';

const RESULT_TEXT: Record<SendResult, string> = {
  sent: 'מחובר. אחרי כל שיעור, חזרה או שיחה זה יירשם ב״היום שלי״.',
  denied: 'אין הרשאה. צריך להדביק את חוקי תיבת הדואר ב־Firestore (באפליקציית ״היום שלי״).',
  offline: 'אין חיבור כרגע. זה יישלח כשיהיה אינטרנט.',
  failed: 'השליחה לא הצליחה. ננסה שוב אחר כך.',
};

function initialStatus(): string {
  if (!myDayCode()) return '';
  const waiting = pendingItems().length;
  return waiting ? `מחובר. ממתינים לשליחה: ${waiting}.` : RESULT_TEXT.sent;
}

/** Profile: the optional link to the "היום שלי" app (src/lib/my-day.ts). */
export function MyDaySettings() {
  const [connected, setConnected] = useState(() => myDayCode() !== '');
  const [code, setCode] = useState('');
  const [status, setStatus] = useState(initialStatus);

  async function submit(e: FormEvent) {
    e.preventDefault();
    if (!connectMyDay(code)) {
      setStatus('הקוד לא נראה תקין. מעתיקים אותו מ״היום שלי״ בלחיצה על ״העתקת הקוד״.');
      return;
    }
    setConnected(true);
    setCode('');
    setStatus(RESULT_TEXT[await flushMyDay()]);
  }

  return (
    <section className="panel my-day">
      <h3>חיבור לאפליקציית ״היום שלי״</h3>
      <p className="muted">
        לא חובה. אחרי לימוד נשלחת לתיבת הדואר של ״היום שלי״ הודעה קצרה (כמה דקות למדתם ומתי), כדי לסמן את יעד האנגלית.
      </p>
      {connected ? (
        <button
          type="button"
          className="btn ghost small"
          onClick={() => {
            disconnectMyDay();
            setConnected(false);
            setStatus('');
          }}
        >
          ניתוק החיבור
        </button>
      ) : (
        <form onSubmit={submit} noValidate>
          <label className="field">
            <span>קוד תיבת הדואר (מלשונית היעדים ב״היום שלי״)</span>
            <input
              type="text"
              dir="ltr"
              value={code}
              onChange={(e) => setCode(e.target.value)}
              autoComplete="off"
              autoCapitalize="off"
              spellCheck={false}
            />
          </label>
          <button type="submit" className="btn secondary small" disabled={!code.trim()}>
            חיבור
          </button>
        </form>
      )}
      <p className="muted" role="status">
        {status}
      </p>
    </section>
  );
}
