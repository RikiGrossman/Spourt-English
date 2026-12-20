import { describe, expect, it } from 'vitest';
import { decide, type ExtrasDoc } from './extras';

const server = (updated: number): ExtrasDoc => ({ gems: {}, pet: null, updated });

describe('decide', () => {
  it('uploads when the account has no copy yet', () => {
    expect(decide({ changed: 0, synced: 0 }, null)).toBe('push');
    expect(decide({ changed: 50, synced: 10 }, null)).toBe('push');
  });

  it('takes the account copy on a device that never synced, even after local changes', () => {
    expect(decide({ changed: 0, synced: 0 }, server(100))).toBe('adopt');
    expect(decide({ changed: 500, synced: 0 }, server(100))).toBe('adopt');
  });

  it('uploads local changes made since the last sync', () => {
    expect(decide({ changed: 200, synced: 100 }, server(100))).toBe('push');
  });

  it('takes a newer account copy when this device has no new changes', () => {
    expect(decide({ changed: 100, synced: 100 }, server(300))).toBe('adopt');
  });

  it('does nothing when already in step', () => {
    expect(decide({ changed: 100, synced: 100 }, server(100))).toBe('none');
  });
});
