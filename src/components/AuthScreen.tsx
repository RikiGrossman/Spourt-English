import { useState, type FormEvent } from 'react';
import type { AuthResponse } from '../../shared/api';
import { api, errorMessage } from '../lib/api';
import { PASSWORD_RESET, PRIVACY_URL, TERMS_URL } from '../lib/config';
import { GOOGLE_ENABLED, startGoogleSignIn } from '../lib/google-auth';
import { Icon } from './Icon';

interface Props {
  /** `mode` tells a new account ('register') from a login. */
  onSignedIn: (res: AuthResponse, mode: SignInMode) => void;
  onCancel: () => void;
  initialMode?: Mode;
  /** An error from an earlier attempt (e.g. a Google sign-in that did not finish). */
  notice?: string | null;
}

export type SignInMode = 'register' | 'login';
/** 'forgot' asks for a password-reset email. */
export type Mode = SignInMode | 'forgot';

export const MIN_PASSWORD = 8;

/** Validates the form before sending; returns a Hebrew message or null. */
export function validateAuth(mode: Mode, email: string, password: string, displayName: string): string | null {
  if (mode === 'register' && displayName.trim().length < 2) return 'השם צריך להכיל לפחות 2 תווים.';
  if (!/^[^\s@]+@[^\s@]+\.[^\s@]+$/.test(email.trim())) return 'כתובת האימייל לא תקינה.';
  if (mode === 'forgot') return null;
  if (mode === 'login' && !password) return 'יש להזין סיסמה.';
  // Same minimum as the server (server/src/routes/auth.ts).
  if (mode === 'register' && password.length < MIN_PASSWORD) return `הסיסמה צריכה להכיל לפחות ${MIN_PASSWORD} תווים.`;
  return null;
}

/** Optional sign-in / sign-up. Guests can use the whole app without it. */
export function AuthScreen({ onSignedIn, onCancel, initialMode = 'register', notice = null }: Props) {
  const [mode, setMode] = useState<Mode>(initialMode);
  const [email, setEmail] = useState('');
  const [password, setPassword] = useState('');
  const [displayName, setDisplayName] = useState('');
  const [error, setError] = useState<string | null>(notice);
  const [busy, setBusy] = useState(false);
  /** The reset email went out (only in 'forgot' mode). */
  const [sent, setSent] = useState(false);

  function switchMode(next: Mode) {
    setMode(next);
    setError(null);
    setSent(false);
  }

  /** Opens Google's sign-in; the result comes back through App (useGoogleReturn). */
  async function google() {
    setBusy(true);
    setError(null);
    try {
      await startGoogleSignIn();
    } catch (err) {
      setError(errorMessage(err));
    }
    setBusy(false);
  }

  async function submit(e: FormEvent) {
    e.preventDefault();
    const invalid = validateAuth(mode, email, password, displayName);
    if (invalid) {
      setError(invalid);
      return;
    }
    setBusy(true);
    setError(null);
    try {
      if (mode === 'forgot') {
        await api.requestPasswordReset(email.trim());
        setSent(true);
        setBusy(false);
        return;
      }
      const res =
        mode === 'register'
          ? await api.register({ email: email.trim(), password, displayName: displayName.trim() })
          : await api.login({ email: email.trim(), password });
      onSignedIn(res, mode);
    } catch (err) {
      setError(errorMessage(err));
      setBusy(false);
    }
  }

  return (
    <div className="auth">
      <header className="auth-header">
        <button type="button" className="icon-btn" onClick={onCancel} aria-label="חזרה">
          <Icon name="x" />
        </button>
      </header>
      <form className="auth-form" onSubmit={submit} noValidate>
        <h1>{mode === 'register' ? 'יצירת פרופיל' : mode === 'login' ? 'התחברות' : 'שכחתי סיסמה'}</h1>
        <p className="lead">
          {mode === 'register'
            ? 'שמרו את ההתקדמות, למדו מכל מכשיר והתחרו בליגה השבועית.'
            : mode === 'login'
              ? 'ברוכים השבים! ההתקדמות מהמכשיר הזה תתמזג עם החשבון.'
              : 'הזינו את האימייל של החשבון, ונשלח אליו קישור לבחירת סיסמה חדשה.'}
        </p>
        {mode === 'register' && (
          <label className="field">
            <span>שם תצוגה</span>
            <input
              value={displayName}
              onChange={(e) => setDisplayName(e.target.value)}
              autoComplete="nickname"
              maxLength={40}
              required
            />
          </label>
        )}
        <label className="field">
          <span>אימייל</span>
          <input
            type="email"
            dir="ltr"
            value={email}
            onChange={(e) => setEmail(e.target.value)}
            autoComplete="email"
            inputMode="email"
            required
          />
        </label>
        {mode !== 'forgot' && (
          <label className="field">
            <span>סיסמה</span>
            <input
              type="password"
              dir="ltr"
              value={password}
              onChange={(e) => setPassword(e.target.value)}
              autoComplete={mode === 'register' ? 'new-password' : 'current-password'}
              required
            />
          </label>
        )}
        {sent && (
          <p className="form-success" role="status">
            אם יש חשבון עם האימייל הזה, שלחנו אליו קישור לבחירת סיסמה חדשה. בדקו גם בתיקיית הספאם.
          </p>
        )}
        <div className="form-error" role="alert" aria-live="polite">
          {error}
        </div>
        <button type="submit" className="btn primary wide" disabled={busy}>
          {busy
            ? 'רגע…'
            : mode === 'register'
              ? 'יצירת חשבון'
              : mode === 'login'
                ? 'כניסה'
                : sent
                  ? 'שליחה חוזרת'
                  : 'שליחת קישור'}
        </button>
        {GOOGLE_ENABLED && mode !== 'forgot' && (
          <>
            <div className="auth-or" aria-hidden="true">
              או
            </div>
            <button type="button" className="btn ghost wide google-btn" onClick={() => void google()} disabled={busy}>
              <svg className="google-logo" viewBox="0 0 48 48" width="18" height="18" aria-hidden="true">
                <path
                  fill="#EA4335"
                  d="M24 9.5c3.5 0 6.6 1.2 9.1 3.6l6.8-6.8C35.8 2.4 30.3 0 24 0 14.6 0 6.5 5.4 2.6 13.2l7.9 6.1C12.4 13.6 17.7 9.5 24 9.5z"
                />
                <path
                  fill="#4285F4"
                  d="M46.5 24.5c0-1.6-.1-3.1-.4-4.5H24v9h12.7c-.6 3-2.3 5.5-4.8 7.2l7.5 5.8c4.4-4.1 7.1-10.1 7.1-17.5z"
                />
                <path
                  fill="#FBBC05"
                  d="M10.5 28.7c-.5-1.5-.8-3.1-.8-4.7s.3-3.2.8-4.7l-7.9-6.1C.9 16.4 0 20.1 0 24s.9 7.6 2.6 10.8l7.9-6.1z"
                />
                <path
                  fill="#34A853"
                  d="M24 48c6.5 0 11.9-2.1 15.9-5.8l-7.5-5.8c-2.1 1.4-4.9 2.3-8.4 2.3-6.3 0-11.6-4.1-13.5-9.8l-7.9 6.1C6.5 42.6 14.6 48 24 48z"
                />
              </svg>
              המשך עם Google
            </button>
          </>
        )}
        {mode === 'login' && PASSWORD_RESET && (
          <button type="button" className="link-btn" onClick={() => switchMode('forgot')}>
            שכחתי סיסמה
          </button>
        )}
        {mode === 'register' && (
          <p className="legal-note">
            ביצירת חשבון את/ה מסכים/ה ל
            <a href={TERMS_URL} target="_blank" rel="noopener">
              תנאי השימוש
            </a>{' '}
            ול
            <a href={PRIVACY_URL} target="_blank" rel="noopener">
              מדיניות הפרטיות
            </a>
            .
          </p>
        )}
        <button type="button" className="link-btn" onClick={() => switchMode(mode === 'login' ? 'register' : 'login')}>
          {mode === 'register'
            ? 'כבר יש לי חשבון – התחברות'
            : mode === 'login'
              ? 'אין לי חשבון – הרשמה'
              : 'חזרה להתחברות'}
        </button>
      </form>
    </div>
  );
}
