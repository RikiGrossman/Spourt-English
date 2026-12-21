import { describe, expect, it } from 'vitest';
import { GOOGLE_APP_REDIRECT, SIDELOAD_APP_REDIRECT, isGoogleReturn, parseGoogleCallback } from './google-auth';

describe('parseGoogleCallback', () => {
  it('reads the code from the app link', () => {
    expect(parseGoogleCallback(`${GOOGLE_APP_REDIRECT}?code=abc123`)).toEqual({ code: 'abc123', error: null });
  });

  it('reads an error Supabase passes back', () => {
    const cb = parseGoogleCallback(`${GOOGLE_APP_REDIRECT}?error=access_denied&error_description=User+denied`);
    expect(cb?.code).toBeNull();
    expect(cb?.error).toBe('User denied');
  });

  it('reads the link of the sideload edition with its own scheme', () => {
    expect(parseGoogleCallback(`${SIDELOAD_APP_REDIRECT}?code=xyz`, SIDELOAD_APP_REDIRECT)).toEqual({
      code: 'xyz',
      error: null,
    });
    expect(parseGoogleCallback(`${SIDELOAD_APP_REDIRECT}?code=xyz`)).toBeNull();
  });

  it('ignores other links', () => {
    expect(parseGoogleCallback('https://example.com/?code=abc')).toBeNull();
    expect(parseGoogleCallback('com.baktana.english://join?code=abc')).toBeNull();
  });
});

describe('isGoogleReturn', () => {
  it('is true when Supabase put tokens or an error in the page hash', () => {
    expect(isGoogleReturn('#access_token=x&refresh_token=y&token_type=bearer')).toBe(true);
    expect(isGoogleReturn('#error=access_denied&error_description=denied')).toBe(true);
  });

  it('is false for a password-reset email link, which also carries an access token', () => {
    expect(isGoogleReturn('#access_token=x&refresh_token=y&token_type=bearer&type=recovery')).toBe(false);
  });

  it('is false for an ordinary page', () => {
    expect(isGoogleReturn('')).toBe(false);
    expect(isGoogleReturn('#/lesson')).toBe(false);
  });
});
