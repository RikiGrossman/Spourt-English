/**
 * The same app was also published as Spourt English, whose localStorage keys start with
 * `spourt-english:`. Both sites live on the same origin (rikigrossman.github.io), so when a key of this
 * app has never been written, the old key (if the same storage still holds one) is read instead, and an
 * existing learner's pet and gems carry over. Nothing is ever deleted: the old value stays where it is.
 */
export const LEGACY_PREFIX = 'spourt-english:';
export const PREFIX = 'baktana-english:';

/** The key this app used under its old name. */
export const legacyKey = (key: string) => (key.startsWith(PREFIX) ? LEGACY_PREFIX + key.slice(PREFIX.length) : key);

/** The stored value of `key`, or – only when `key` was never written – of its old Spourt name. */
export function readWithLegacy(key: string): string | null {
  const own = localStorage.getItem(key);
  if (own !== null) return own;
  const old = legacyKey(key);
  return old === key ? null : localStorage.getItem(old);
}
