/**
 * Backs up the gems and the pet (both kept in localStorage) to the account, so they come back
 * on a new phone, a reinstall or the Google Play edition. One document per learner
 * (public.extras); the newer `updated` wins – no merging, since the state is one learner's.
 */
import { useEffect, useRef } from 'react';
import { parseGems, type GemState } from './gems';
import { parsePet, type PetState } from './pet';

export interface ExtrasDoc {
  gems: unknown;
  pet: unknown;
  /** When this copy was last changed on a device (ms). */
  updated: number;
}

/** The backend calls useExtrasSync needs (Supabase only; the REST server has none). */
export interface ExtrasClient {
  getExtras: () => Promise<ExtrasDoc | null>;
  putExtras: (doc: ExtrasDoc) => Promise<void>;
}

export const EXTRAS_META_KEY = 'baktana-english:extras-sync:v1';

/** `changed`: last local change (ms); `synced`: the `updated` of the copy last matched with the account. */
export interface ExtrasMeta {
  changed: number;
  synced: number;
}

export function loadMeta(): ExtrasMeta {
  try {
    const raw = JSON.parse(localStorage.getItem(EXTRAS_META_KEY) ?? 'null') as Partial<ExtrasMeta> | null;
    const n = (v: unknown) => (typeof v === 'number' && Number.isFinite(v) && v >= 0 ? v : 0);
    return { changed: n(raw?.changed), synced: n(raw?.synced) };
  } catch {
    return { changed: 0, synced: 0 };
  }
}

export function saveMeta(meta: ExtrasMeta) {
  try {
    localStorage.setItem(EXTRAS_META_KEY, JSON.stringify(meta));
  } catch {
    // Ignore – the next start just compares again.
  }
}

/**
 * What to do after reading the account's copy:
 * - 'adopt': take the account's copy (this device never synced, or only the account changed);
 * - 'push': upload this device's copy (it changed since the last sync, or the account has none);
 * - 'none': already in step.
 * A device that never synced takes the account's copy even if it earned a few gems meanwhile,
 * so a fresh install never overwrites the real balance with a near-empty one.
 */
export function decide(meta: ExtrasMeta, server: ExtrasDoc | null): 'adopt' | 'push' | 'none' {
  if (!server) return 'push';
  if (meta.synced === 0) return 'adopt';
  if (meta.changed > meta.synced) return 'push';
  if (server.updated > meta.synced) return 'adopt';
  return 'none';
}

export interface ExtrasSyncArgs {
  signedIn: boolean;
  gems: GemState;
  pet: PetState | null;
  setGems: (g: GemState) => void;
  setPet: (p: PetState | null) => void;
  client: ExtrasClient;
}

/** Keeps the gems and the pet in step with the account while signed in. Never throws. */
export function useExtrasSync({ signedIn, gems, pet, setGems, setPet, client }: ExtrasSyncArgs) {
  const state = useRef({ gems, pet });
  state.current = { gems, pet };
  const setters = useRef({ setGems, setPet });
  setters.current = { setGems, setPet };
  /** The state last seen (or applied from the account), to tell real local changes apart. */
  const snapshot = useRef(JSON.stringify({ gems, pet }));
  const ready = useRef(false);
  const timer = useRef<ReturnType<typeof setTimeout> | undefined>(undefined);

  const push = useRef(async () => {
    const meta = loadMeta();
    const doc: ExtrasDoc = { gems: state.current.gems, pet: state.current.pet, updated: meta.changed || Date.now() };
    try {
      await client.putExtras(doc);
      saveMeta({ changed: doc.updated, synced: doc.updated });
    } catch {
      // Offline or signed out – retried on the next change or start.
    }
  });

  // A local change: remember when, and upload shortly after (once the first pull is done).
  useEffect(() => {
    const json = JSON.stringify({ gems, pet });
    if (json === snapshot.current) return;
    snapshot.current = json;
    saveMeta({ ...loadMeta(), changed: Date.now() });
    if (!signedIn || !ready.current) return;
    clearTimeout(timer.current);
    timer.current = setTimeout(() => void push.current(), 2000);
  }, [gems, pet, signedIn]);

  // Sign-in and app start: read the account's copy and decide.
  useEffect(() => {
    if (!signedIn) {
      ready.current = false;
      return;
    }
    let live = true;
    client
      .getExtras()
      .then((server) => {
        if (!live) return;
        const action = decide(loadMeta(), server);
        if (action === 'adopt' && server) {
          const nextGems = parseGems(JSON.stringify(server.gems ?? null));
          const nextPet = parsePet(JSON.stringify(server.pet ?? null));
          snapshot.current = JSON.stringify({ gems: nextGems, pet: nextPet });
          setters.current.setGems(nextGems);
          setters.current.setPet(nextPet);
          saveMeta({ changed: server.updated, synced: server.updated });
        } else if (action === 'push') {
          void push.current();
        }
        ready.current = true;
      })
      .catch(() => {
        // Offline, or a backend without extras – the local copy stays as it is.
      });
    return () => {
      live = false;
    };
  }, [signedIn, client]);

  useEffect(() => () => clearTimeout(timer.current), []);
}
