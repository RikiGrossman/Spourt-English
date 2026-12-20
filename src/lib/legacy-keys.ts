/**
 * The same app used to be published as Baktana English, whose localStorage keys start with
 * `baktana-english:`. When a key of this app has never been written, the old key (if the same
 * storage still holds one) is read instead, so an existing learner's pet and gems carry over.
 * Nothing is ever deleted: the old value stays where it is.
 */
export const LEGACY_PREFIX = 'baktana-english:';
export const PREFIX = 'spourt-english:';

/** The key this app used under its old name. */
export const legacyKey = (key: string) => (key.startsWith(PREFIX) ? LEGACY_PREFIX + key.slice(PREFIX.length) : key);

/** The stored value of `key`, or – only when `key` was never written – of its old Baktana name. */
export function readWithLegacy(key: string): string | null {
  const own = localStorage.getItem(key);
  if (own !== null) return own;
  const old = legacyKey(key);
  return old === key ? null : localStorage.getItem(old);
}
