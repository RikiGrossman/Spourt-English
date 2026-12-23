import { MAX_MISTAKES, type Mistake } from '../../shared/call';
import type { CallResult } from '../components/call/CallSummary';
import { summarizeCall } from './call-api';

export interface CallReview {
  mistakes: Mistake[];
  /** The summary request failed, so only the teacher's live corrections (if any) are listed. */
  failed: boolean;
}

/**
 * The main mistakes of a finished call. When the summary can't be had (offline, daily limit), the
 * teacher's corrections from the call stand in. Never rejects.
 */
export async function reviewCall(result: CallResult, summarize = summarizeCall): Promise<CallReview> {
  if (result.turns === 0) return { mistakes: [], failed: false };
  const history = result.lines.map(({ role, text }) => ({ role, text }));
  try {
    return { mistakes: await summarize(result.persona.id, history), failed: false };
  } catch {
    const unique = new Map(result.corrections.map((c) => [c.corrected.toLowerCase(), c]));
    return { mistakes: [...unique.values()].slice(0, MAX_MISTAKES), failed: true };
  }
}
