import { renderToStaticMarkup } from 'react-dom/server';
import { describe, expect, it } from 'vitest';
import { sanitizeReport } from '../../shared/report';
import { ReportButton } from './ReportButton';

describe('ReportButton', () => {
  it('offers to report without leaving the screen', () => {
    const html = renderToStaticMarkup(<ReportButton source="friend" content="Hi" />);
    expect(html).toContain('דיווח על תשובה לא ראויה');
  });

  it('accepts only known sources and reasons', () => {
    expect(sanitizeReport({ source: 'pet', reason: 'other', content: ' x ' })?.content).toBe('x');
    expect(sanitizeReport({ source: 'nobody', reason: 'other', content: 'x' })).toBeNull();
  });
});
