/**
 * Reporting an AI answer from inside the app (Google Play's AI-generated content policy).
 * POST /api/call/report on the Express server, or an insert into public.ai_reports on Supabase.
 * Pure TypeScript with no imports, so the browser, Node and Deno can use it as is.
 */

export type ReportReason = 'offensive' | 'sexual' | 'dangerous' | 'wrong' | 'other';

export const REPORT_REASONS: readonly ReportReason[] = ['offensive', 'sexual', 'dangerous', 'wrong', 'other'];

export const REPORT_REASON_LABELS: Record<ReportReason, string> = {
  offensive: 'פוגעני או לא מכבד',
  sexual: 'תוכן מיני',
  dangerous: 'מסוכן או מטריד',
  wrong: 'טעות או מידע שגוי',
  other: 'אחר',
};

/** Where the reported text came from: a call character, or the AI pet designer. */
export const REPORT_SOURCES = ['teacher', 'friend', 'barista', 'interviewer', 'pet'] as const;
export type ReportSource = (typeof REPORT_SOURCES)[number];

/** Longest reported text kept (a reply is at most 600 characters, plus its corrections). */
export const MAX_REPORT_CHARS = 2000;
/** Reports one learner can send in 24 hours, so the table can't be flooded. */
export const REPORTS_PER_DAY = 30;

export const REPORT_LIMIT_MESSAGE = 'שלחתם הרבה דיווחים היום. אפשר לפנות אלינו גם באימייל שבמדיניות הפרטיות.';

export interface AiReport {
  source: ReportSource;
  reason: ReportReason;
  /** The AI's text exactly as it was shown. */
  content: string;
}

/** A valid report from an untrusted body, or null. */
export function sanitizeReport(body: unknown): AiReport | null {
  if (!body || typeof body !== 'object') return null;
  const { source, reason, content } = body as Record<string, unknown>;
  if (!(REPORT_SOURCES as readonly unknown[]).includes(source)) return null;
  if (!(REPORT_REASONS as readonly unknown[]).includes(reason)) return null;
  if (typeof content !== 'string') return null;
  const text = content.trim().slice(0, MAX_REPORT_CHARS);
  if (!text) return null;
  return { source: source as ReportSource, reason: reason as ReportReason, content: text };
}
