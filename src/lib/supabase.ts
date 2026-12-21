import { createClient, type SupabaseClient } from '@supabase/supabase-js';
import { SUPABASE_ANON_KEY, SUPABASE_URL } from './config';

let client: SupabaseClient | undefined;

let oauthClient: SupabaseClient | undefined;

/**
 * A second client used only for "Sign in with Google" inside the Android app. It uses the PKCE flow
 * (the code that comes back in the app link is useless without the verifier kept here), while the
 * main client keeps its default flow so confirmation emails still work from any device. After the
 * code exchange the session is handed to the main client (src/lib/google-auth.ts).
 */
export function getOAuthSupabase(): SupabaseClient {
  oauthClient ??= createClient(SUPABASE_URL, SUPABASE_ANON_KEY, {
    auth: {
      flowType: 'pkce',
      persistSession: true,
      autoRefreshToken: false,
      detectSessionInUrl: false,
      storageKey: 'baktana-english:supabase-oauth',
    },
  });
  return oauthClient;
}

/** The shared Supabase client; its session is kept (and refreshed) in localStorage. */
export function getSupabase(): SupabaseClient {
  client ??= createClient(SUPABASE_URL, SUPABASE_ANON_KEY, {
    auth: { persistSession: true, autoRefreshToken: true, storageKey: 'baktana-english:supabase' },
  });
  return client;
}
