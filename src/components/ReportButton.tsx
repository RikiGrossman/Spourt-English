import { useState } from 'react';
import { REPORT_REASONS, REPORT_REASON_LABELS, type ReportReason, type ReportSource } from '../../shared/report';
import { errorMessage } from '../lib/api';
import { reportAiAnswer } from '../lib/call-api';
import { Icon } from './Icon';

interface Props {
  source: ReportSource;
  /** The AI's text exactly as it was shown. Give the component this as its `key` too. */
  content: string;
}

type State = { kind: 'closed' | 'open' | 'sending' | 'sent' } | { kind: 'error'; message: string };

/** "Report this answer": pick a reason, without leaving the screen. Required for AI content by Google Play. */
export function ReportButton({ source, content }: Props) {
  const [state, setState] = useState<State>({ kind: 'closed' });

  async function send(reason: ReportReason) {
    setState({ kind: 'sending' });
    try {
      await reportAiAnswer({ source, reason, content });
      setState({ kind: 'sent' });
    } catch (e) {
      setState({ kind: 'error', message: errorMessage(e) });
    }
  }

  if (state.kind === 'sent') {
    return (
      <p className="report-done" role="status">
        <Icon name="circle-check" /> תודה, הדיווח התקבל ונבדוק אותו.
      </p>
    );
  }
  if (state.kind === 'closed') {
    return (
      <button type="button" className="link-btn report-open" onClick={() => setState({ kind: 'open' })}>
        <Icon name="flag" /> דיווח על תשובה לא ראויה
      </button>
    );
  }
  return (
    <div className="report-box" role="group" aria-label="למה מדווחים?">
      <p>למה מדווחים? התשובה תישלח אלינו לבדיקה.</p>
      <div className="report-reasons">
        {REPORT_REASONS.map((reason) => (
          <button
            key={reason}
            type="button"
            className="report-reason"
            disabled={state.kind === 'sending'}
            onClick={() => void send(reason)}
          >
            {REPORT_REASON_LABELS[reason]}
          </button>
        ))}
      </div>
      {state.kind === 'error' && (
        <p className="form-error" role="alert">
          {state.message}
        </p>
      )}
      <button type="button" className="link-btn" onClick={() => setState({ kind: 'closed' })}>
        ביטול
      </button>
    </div>
  );
}
