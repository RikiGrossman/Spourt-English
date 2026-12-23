import { useEffect, useRef, useState } from 'react';
import type { CallReview } from '../../lib/call-mistakes';
import type { Correction, Persona } from '../../../shared/call';
import { formatDuration, type CallLine } from '../../lib/call';
import { ReportButton } from '../ReportButton';
import { PersonaPortrait } from './PersonaPortrait';
import { personaStyle } from './persona-style';
import { Icon } from '../Icon';

export interface CallResult {
  persona: Persona;
  durationMs: number;
  turns: number;
  corrections: Correction[];
  /** The whole conversation, so an answer can still be reported after hanging up. */
  lines: CallLine[];
}

interface Props {
  result: CallResult;
  /** Points this call added to the learner's score. */
  xp: number;
  /** The main mistakes, still on their way when the screen opens. */
  review: Promise<CallReview>;
  onNewCall: () => void;
  onBack: () => void;
}

function encouragement(turns: number): string {
  if (turns === 0) return 'בפעם הבאה נסו להגיד משהו – אפילו משפט אחד זה התחלה מצוינת!';
  if (turns < 4) return 'התחלה טובה! כל משפט באנגלית מקרב אתכם לדבר בביטחון.';
  if (turns < 10) return 'כל הכבוד! ניהלתם שיחה של ממש באנגלית.';
  return 'וואו, איזו שיחה! אתם כבר מדברים אנגלית בביטחון.';
}

/** After hanging up: how long the call was, how much the learner said and what the teacher fixed. */
export function CallSummary({ result, xp, review, onNewCall, onBack }: Props) {
  const { persona, durationMs, turns, corrections } = result;
  const heading = useRef<HTMLHeadingElement>(null);

  useEffect(() => heading.current?.focus(), []);

  const [mistakes, setMistakes] = useState<CallReview | null>(null);
  useEffect(() => {
    let live = true;
    void review.then((r) => live && setMistakes(r));
    return () => {
      live = false;
    };
  }, [review]);

  // The teacher's live corrections that didn't make the top mistakes, so nothing is listed twice.
  const listed = new Set(mistakes?.mistakes.map((m) => m.corrected.toLowerCase()));
  const others = persona.corrects && mistakes ? corrections.filter((c) => !listed.has(c.corrected.toLowerCase())) : [];

  return (
    <div className="call-summary">
      <div className="call-summary-avatar" style={personaStyle(persona.color)} aria-hidden="true">
        <PersonaPortrait persona={persona} still />
      </div>
      <h1 ref={heading} tabIndex={-1}>
        השיחה עם <span dir="ltr">{persona.name}</span> הסתיימה
      </h1>
      <p className="call-summary-cheer">{encouragement(turns)}</p>
      <p className="call-summary-points" role="status">
        {xp > 0
          ? `בשיחה זו צברתם ${xp} נקודות – על ${turns === 1 ? 'משפט אחד' : `${turns} משפטים`} שאמרתם!`
          : 'בשיחה זו לא צברתם נקודות. כל משפט שתגידו בשיחה הבאה יזכה אתכם בנקודות.'}
      </p>

      <div className="call-stats">
        <div className="call-stat">
          <span className="call-stat-value" dir="ltr">
            {formatDuration(durationMs)}
          </span>
          <span className="call-stat-label">משך השיחה</span>
        </div>
        <div className="call-stat">
          <span className="call-stat-value">{turns}</span>
          <span className="call-stat-label">משפטים שאמרתם</span>
        </div>
        <div className="call-stat call-stat-xp">
          <span className="call-stat-value" dir="ltr">
            +{xp}
          </span>
          <span className="call-stat-label">נקודות</span>
        </div>
      </div>

      {turns > 0 && (
        <section className="call-learned call-mistakes" aria-labelledby="call-mistakes-title" aria-live="polite">
          <h2 id="call-mistakes-title">
            <Icon name="brain" /> הטעויות העיקריות לחזרה
          </h2>
          {!mistakes ? (
            <p className="muted">עוברים על השיחה…</p>
          ) : mistakes.mistakes.length > 0 ? (
            <>
              <ol>
                {mistakes.mistakes.map((m) => (
                  <li key={m.corrected}>
                    <CorrectionView correction={m} />
                  </li>
                ))}
              </ol>
              <p className="muted">נוספו לחזרה החכמה במכשיר הזה.</p>
            </>
          ) : (
            <p className="muted">
              {mistakes.failed ? 'לא הצלחנו לבדוק את השיחה הפעם.' : 'לא מצאנו טעויות עיקריות – כל הכבוד!'}
            </p>
          )}
        </section>
      )}

      {others.length > 0 && (
        <section className="call-learned call-more" aria-labelledby="call-learned-title">
          <h2 id="call-learned-title">
            <Icon name="notebook-pen" /> עוד תיקונים מהשיחה
          </h2>
          <ul>
            {others.map((c, i) => (
              <li key={i}>
                <CorrectionView correction={c} />
              </li>
            ))}
          </ul>
        </section>
      )}

      {result.lines.length > 1 && (
        <details className="call-transcript">
          <summary>
            <Icon name="flag" /> דיווח על תשובה מהשיחה
          </summary>
          <ul>
            {result.lines.map(
              (line, i) =>
                i > 0 &&
                line.role === 'assistant' && (
                  <li key={i}>
                    <p dir="ltr" lang="en">
                      {line.text}
                    </p>
                    <ReportButton source={persona.id} content={line.text} />
                  </li>
                ),
            )}
          </ul>
        </details>
      )}

      <div className="call-summary-actions">
        <button type="button" className="btn primary" onClick={onNewCall}>
          שיחה חדשה
        </button>
        <button type="button" className="btn ghost" onClick={onBack}>
          חזרה
        </button>
      </div>
    </div>
  );
}

/** A teacher's correction: the struck original, the corrected sentence and the Hebrew explanation. */
export function CorrectionView({ correction }: { correction: Correction }) {
  return (
    <div className="correction">
      <p className="correction-line" dir="ltr">
        <del aria-label={`במקום: ${correction.original}`}>{correction.original}</del>
        <span aria-hidden="true"> → </span>
        <ins aria-label={`עדיף: ${correction.corrected}`}>{correction.corrected}</ins>
      </p>
      {correction.explanationHe && <p className="correction-why">{correction.explanationHe}</p>}
    </div>
  );
}
