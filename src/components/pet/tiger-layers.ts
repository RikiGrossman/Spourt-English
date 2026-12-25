/**
 * The drawn tiger: WebP layers on one square canvas, made by tools/pet-lab (python3 export.py).
 * Vite gives each file its final URL, so they work under a base path and inside the Android app.
 */
const files = import.meta.glob<string>('../../assets/pet/tiger/*.webp', {
  eager: true,
  query: '?url',
  import: 'default',
});

export function tigerLayer(name: string): string {
  return files[`../../assets/pet/tiger/${name}.webp`];
}

export const TIGER_AGES = ['cub', 'teen', 'adult', 'legend'] as const;
