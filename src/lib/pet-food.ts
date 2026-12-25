/**
 * Feeding the pet 🍎: finished lessons bring food (a flawless one adds a cookie), more can be bought
 * with gems, and the pet asks for what it wants in a short English sentence. There is no hunger,
 * sickness or penalty: a wrong choice only gets a smile and the sentence again.
 * Kept inside the pet's state (localStorage).
 */

export const FOODS = [
  { id: 'apple', name: 'תפוח', english: 'an apple', gems: 3 },
  { id: 'banana', name: 'בננה', english: 'a banana', gems: 3 },
  { id: 'carrot', name: 'גזר', english: 'a carrot', gems: 3 },
  { id: 'fish', name: 'דג', english: 'a fish', gems: 5 },
  { id: 'bread', name: 'לחם', english: 'some bread', gems: 4 },
  { id: 'cookie', name: 'עוגייה', english: 'a cookie', gems: 6 },
] as const;

export type FoodId = (typeof FOODS)[number]['id'];

/** The most of one food that can be kept. */
export const FOOD_MAX = 99;

export interface Pantry {
  stock: Record<FoodId, number>;
  /** What the pet is asking for: always something in stock, or null when there is nothing. */
  want: FoodId | null;
  /** Lessons that brought food (they take turns between the foods). */
  lessons: number;
  /** Times the pet was fed. */
  fed: number;
}

const emptyStock = () => Object.fromEntries(FOODS.map((f) => [f.id, 0])) as Record<FoodId, number>;

export const initialPantry = (): Pantry => ({ stock: emptyStock(), want: null, lessons: 0, fed: 0 });

export function foodById(id: FoodId) {
  return FOODS.find((f) => f.id === id)!;
}

export function requestSentence(id: FoodId): string {
  return `I want ${foodById(id).english}`;
}

/** Keeps the current request while it is in stock; otherwise picks another food that is. */
function withRequest(pantry: Pantry, avoid: FoodId | null = null): Pantry {
  if (pantry.want && pantry.stock[pantry.want] > 0 && pantry.want !== avoid) return pantry;
  const inStock = FOODS.map((f) => f.id).filter((id) => pantry.stock[id] > 0);
  const others = inStock.filter((id) => id !== avoid);
  const choices = others.length ? others : inStock;
  return { ...pantry, want: choices.length ? choices[pantry.fed % choices.length] : null };
}

const count = (v: unknown) => (typeof v === 'number' && Number.isFinite(v) && v >= 0 ? Math.floor(v) : 0);

/** Reads a saved pantry; a pet saved before feeding existed gets an empty one. */
export function parsePantry(raw: unknown): Pantry {
  const d = (raw && typeof raw === 'object' ? raw : {}) as Record<string, unknown>;
  const saved = (d.stock && typeof d.stock === 'object' ? d.stock : {}) as Record<string, unknown>;
  const stock = emptyStock();
  for (const f of FOODS) stock[f.id] = Math.min(FOOD_MAX, count(saved[f.id]));
  const want = FOODS.find((f) => f.id === d.want)?.id ?? null;
  return withRequest({ stock, want, lessons: count(d.lessons), fed: count(d.fed) });
}

function add(stock: Record<FoodId, number>, id: FoodId): Record<FoodId, number> {
  return { ...stock, [id]: Math.min(FOOD_MAX, stock[id] + 1) };
}

/** A finished lesson brings one food; a flawless one brings a cookie too. */
export function lessonFood(pantry: Pantry, flawless: boolean): Pantry {
  const turns = FOODS.filter((f) => f.id !== 'cookie');
  let stock = add(pantry.stock, turns[pantry.lessons % turns.length].id);
  if (flawless) stock = add(stock, 'cookie');
  return withRequest({ ...pantry, stock, lessons: pantry.lessons + 1 });
}

/** Buys one food (the caller takes the gems), or null when it can't be afforded or kept. */
export function buyFood(pantry: Pantry, id: FoodId, gems: number): { pantry: Pantry; cost: number } | null {
  const cost = foodById(id).gems;
  if (gems < cost || pantry.stock[id] >= FOOD_MAX) return null;
  return { pantry: withRequest({ ...pantry, stock: add(pantry.stock, id) }), cost };
}

/** Offers a food: the one asked for is eaten; anything else leaves the pantry as it was. */
export function feed(pantry: Pantry, id: FoodId): { pantry: Pantry; ate: boolean } {
  if (pantry.want !== id || pantry.stock[id] <= 0) return { pantry, ate: false };
  const stock = { ...pantry.stock, [id]: pantry.stock[id] - 1 };
  return { pantry: withRequest({ ...pantry, stock, fed: pantry.fed + 1 }, id), ate: true };
}
