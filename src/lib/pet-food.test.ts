import { describe, expect, it } from 'vitest';
import { adoptPet, parsePet } from './pet';
import { FOOD_MAX, FOODS, buyFood, feed, initialPantry, lessonFood, parsePantry, requestSentence } from './pet-food';

describe('pet food', () => {
  it('brings a food for every lesson, and a cookie for a flawless one', () => {
    let pantry = lessonFood(initialPantry(), false);
    expect(pantry.stock).toMatchObject({ apple: 1, cookie: 0 });
    expect(pantry.want).toBe('apple');
    pantry = lessonFood(pantry, true);
    expect(pantry.stock).toMatchObject({ apple: 1, banana: 1, cookie: 1 });
    expect(pantry.want).toBe('apple');
  });

  it('asks in an English sentence', () => {
    expect(requestSentence('apple')).toBe('I want an apple');
    expect(requestSentence('bread')).toBe('I want some bread');
  });

  it('eats only what it asked for, and a wrong choice costs nothing', () => {
    const pantry = lessonFood(initialPantry(), true);
    expect(feed(pantry, 'cookie')).toEqual({ pantry, ate: false });
    const after = feed(pantry, 'apple');
    expect(after.ate).toBe(true);
    expect(after.pantry.stock.apple).toBe(0);
    expect(after.pantry.want).toBe('cookie');
    expect(feed(after.pantry, 'cookie').pantry.want).toBeNull();
  });

  it('only ever asks for something in stock', () => {
    let pantry = initialPantry();
    for (let i = 0; i < 12; i++) pantry = lessonFood(pantry, i % 3 === 0);
    while (pantry.want) {
      expect(pantry.stock[pantry.want]).toBeGreaterThan(0);
      pantry = feed(pantry, pantry.want).pantry;
    }
    expect(FOODS.every((f) => pantry.stock[f.id] === 0)).toBe(true);
  });

  it('sells food for gems', () => {
    expect(buyFood(initialPantry(), 'fish', 4)).toBeNull();
    const bought = buyFood(initialPantry(), 'fish', 5)!;
    expect(bought.cost).toBe(5);
    expect(bought.pantry.want).toBe('fish');
    expect(buyFood(parsePantry({ stock: { fish: FOOD_MAX } }), 'fish', 100)).toBeNull();
  });

  it('cleans up a saved pantry', () => {
    const pantry = parsePantry({ stock: { apple: -2, banana: 2.7, pizza: 3 }, want: 'apple', fed: 'x' });
    expect(pantry.stock).toEqual({ apple: 0, banana: 2, carrot: 0, fish: 0, bread: 0, cookie: 0 });
    expect(pantry.want).toBe('banana');
    expect(pantry.fed).toBe(0);
  });

  it('reads a pet saved before feeding without losing anything', () => {
    const old: Record<string, unknown> = {
      ...adoptPet('tiger', 'טייגר', 5)!,
      stageSeen: 2,
      accessories: ['scarf'],
      worn: { neck: 'scarf' },
    };
    delete old.food;
    delete old.hatchShown;
    const pet = parsePet(JSON.stringify(old))!;
    expect(pet).toMatchObject({ name: 'טייגר', stageSeen: 2, accessories: ['scarf'], worn: { neck: 'scarf' } });
    expect(pet.food).toEqual(initialPantry());
    expect(pet.hatchShown).toBe(false);
  });
});
