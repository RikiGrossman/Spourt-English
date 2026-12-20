import { afterEach, beforeEach, describe, expect, it, vi } from 'vitest';
import { legacyKey, readWithLegacy } from './legacy-keys';

/** Minimal in-memory localStorage for the node test environment. */
function memoryStorage() {
  const data = new Map<string, string>();
  return {
    getItem: (k: string) => data.get(k) ?? null,
    setItem: (k: string, v: string) => void data.set(k, v),
  };
}

describe('legacy keys', () => {
  beforeEach(() => vi.stubGlobal('localStorage', memoryStorage()));
  afterEach(() => vi.unstubAllGlobals());

  it('maps a key of this app to its old Baktana name', () => {
    expect(legacyKey('spourt-english:pet:v1')).toBe('baktana-english:pet:v1');
    expect(legacyKey('other:key')).toBe('other:key');
  });

  it('reads the old key only when the new one was never written', () => {
    localStorage.setItem('baktana-english:gems:v1', '{"gems":50}');
    expect(readWithLegacy('spourt-english:gems:v1')).toBe('{"gems":50}');
    localStorage.setItem('spourt-english:gems:v1', '{"gems":7}');
    expect(readWithLegacy('spourt-english:gems:v1')).toBe('{"gems":7}');
  });

  it('never deletes the old value', () => {
    localStorage.setItem('baktana-english:pet:v1', 'old');
    readWithLegacy('spourt-english:pet:v1');
    expect(localStorage.getItem('baktana-english:pet:v1')).toBe('old');
  });

  it('is null when neither exists', () => {
    expect(readWithLegacy('spourt-english:pet:v1')).toBeNull();
  });
});
