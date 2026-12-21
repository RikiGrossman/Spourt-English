import { Capacitor } from '@capacitor/core';
import type { AuthResponse } from '../../shared/api';
import { ApiRequestError, OFFLINE_MESSAGE } from './api-error';
import { toAuthResponse } from './cloud';
import { USE_SUPABASE, authRedirectUrl } from './config';

/**
 * "Continue with Google" (Supabase builds only).
 * - Web: supabase-js sends the whole page to Google and back to the site; the session is read
 *   from the URL when the page loads (resumeGoogleSignIn).
 * - Android app: Google refuses to sign in inside a WebView, so the page opens in the phone's
 *   browser; Supabase sends the learner back to GOOGLE_APP_REDIRECT, which the app catches
 *   (appUrlOpen) and finishes with a PKCE code exchange.
 */

/**
 * Where Supabase returns to in the Android app: the app's own id as the link scheme, so the Play edition
 * (com.baktana.english) and the GitHub APK (com.baktana.english.sideload) each get the link back to themselves.
 * Both must be in Supabase's Redirect URLs list (docs/supabase.md).
 */
export const PLAY_APP_REDIRECT = 'com.baktana.english://auth-callback';
export const SIDELOAD_APP_REDIRECT = 'com.baktana.english.sideload://auth-callback';
/** Kept for the Play edition's default (tests, and as the fallback when the app id can't be read). */
export const GOOGLE_APP_REDIRECT = PLAY_APP_REDIRECT;

/** The redirect link for the installed app, from its application id (the manifest's link scheme is the same id). */
export async function appRedirectUrl(): Promise<string> {
  try {
    const { App } = await import('@capacitor/app');
    const { id } = await App.getInfo();
    return id ? `${id}://auth-callback` : GOOGLE_APP_REDIRECT;
  } catch {
    return GOOGLE_APP_REDIRECT;
  }
}

export const GOOGLE_ENABLED = USE_SUPABASE;

const native = Capacitor.isNativePlatform();

export const GOOGLE_FAILED = 'ההתחברות עם Google לא הצליחה. נסו שוב, או התחברו עם אימייל וסיסמה.';

export interface GoogleCallback {
  code: string | null;
  error: string | null;
}

/** Reads the app link (or the page URL) Supabase returned to. Null when it isn't a sign-in return. */
export function parseGoogleCallback(url: string, prefix = GOOGLE_APP_REDIRECT): GoogleCallback | null {
  if (!url.toLowerCase().startsWith(prefix.toLowerCase())) return null;
  let parsed: URL;
  try {
    parsed = new URL(url);
  } catch {
    return null;
  }
  const hash = new URLSearchParams(parsed.hash.replace(/^#/, ''));
  const error =
    parsed.searchParams.get('error_description') ??
    parsed.searchParams.get('error') ??
    hash.get('error_description') ??
    hash.get('error');
  return { code: parsed.searchParams.get('code'), error };
}

/** True when the web page was just opened by Supabase after Google sign-in (tokens or an error in the hash). */
export function isGoogleReturn(hash: string): boolean {
  const params = new URLSearchParams(hash.replace(/^#/, ''));
  // A password-reset email link also carries an access token (type=recovery): that is the reset screen's, not Google's.
  if (params.get('type') === 'recovery') return false;
  return params.has('access_token') || (params.has('error') && params.has('error_description'));
}

/** Starts the sign-in. On the web this leaves the page; in the app it opens the browser. */
export async function startGoogleSignIn(): Promise<void> {
  const supabase = await import('./supabase');
  if (native) {
    const client = supabase.getOAuthSupabase();
    const { data, error } = await client.auth.signInWithOAuth({
      provider: 'google',
      options: {
        redirectTo: await appRedirectUrl(),
        skipBrowserRedirect: true,
        queryParams: { prompt: 'select_account' },
      },
    });
    if (error || !data.url) throw new ApiRequestError(0, 'google', GOOGLE_FAILED);
    const { Browser } = await import('@capacitor/browser');
    await Browser.open({ url: data.url });
    return;
  }
  const { error } = await supabase.getSupabase().auth.signInWithOAuth({
    provider: 'google',
    options: { redirectTo: authRedirectUrl(), queryParams: { prompt: 'select_account' } },
  });
  if (error) throw new ApiRequestError(0, 'google', GOOGLE_FAILED);
}

/** Web: the page was opened by Supabase's redirect – returns the learner whose session it carries. */
export async function resumeGoogleSignIn(): Promise<AuthResponse> {
  const { getSupabase } = await import('./supabase');
  const client = getSupabase();
  // getSession waits for supabase-js to finish reading the tokens from the URL.
  const { data, error } = await client.auth.getSession();
  // Don't leave tokens (or an error) in the address bar.
  window.history.replaceState(null, '', window.location.pathname + window.location.search);
  if (error || !data.session) throw new ApiRequestError(0, 'google', GOOGLE_FAILED);
  return toAuthResponse(client, data.session.user);
}

/** App: finishes the sign-in from the link Supabase returned to (exchanges the code, then hands the session over). */
export async function completeGoogleSignIn(callback: GoogleCallback): Promise<AuthResponse> {
  if (callback.error || !callback.code) throw new ApiRequestError(0, 'google', GOOGLE_FAILED);
  const { getOAuthSupabase, getSupabase } = await import('./supabase');
  const oauth = getOAuthSupabase();
  const { data, error } = await oauth.auth.exchangeCodeForSession(callback.code);
  if (error || !data.session) {
    throw /fetch|network|Load failed/i.test(error?.message ?? '')
      ? new ApiRequestError(0, 'network', OFFLINE_MESSAGE)
      : new ApiRequestError(0, 'google', GOOGLE_FAILED);
  }
  const main = getSupabase();
  const { error: setError } = await main.auth.setSession({
    access_token: data.session.access_token,
    refresh_token: data.session.refresh_token,
  });
  // The main client now owns (and refreshes) the session; drop this copy.
  await oauth.auth.signOut({ scope: 'local' }).catch(() => undefined);
  if (setError) throw new ApiRequestError(0, 'google', GOOGLE_FAILED);
  return toAuthResponse(main, data.session.user);
}

/**
 * Listens for the app link Google sign-in returns to (Android app only). Also handles the case that the
 * app was started by the link. Returns a function that stops listening.
 */
export function listenForGoogleReturn(onCallback: (callback: GoogleCallback) => void): () => void {
  if (!native) return () => undefined;
  let stopped = false;
  let remove: (() => void) | undefined;
  void import('@capacitor/app').then(async ({ App }) => {
    const prefix = await appRedirectUrl();
    const handle = (url: string | undefined) => {
      const callback = url ? parseGoogleCallback(url, prefix) : null;
      if (callback && !stopped) onCallback(callback);
    };
    const listener = await App.addListener('appUrlOpen', (event) => handle(event.url));
    if (stopped) await listener.remove();
    else remove = () => void listener.remove();
    const launch = await App.getLaunchUrl();
    handle(launch?.url);
  });
  return () => {
    stopped = true;
    remove?.();
  };
}
