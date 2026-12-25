import { useRef, useState, type PointerEvent } from 'react';
import { FOODS, requestSentence, type FoodId, type Pantry } from '../../lib/pet-food';
import { canSpeak, speak } from '../../lib/speech';
import { Icon } from '../Icon';
import { tigerLayer } from './tiger-layers';

interface Props {
  name: string;
  pantry: Pantry;
  gems: number;
  /** The learner offered a food (tapped it, or dragged it to the pet). */
  onOffer: (id: FoodId) => void;
  onBuy: (id: FoodId) => void;
  /** What happened with the last food offered. */
  answer: 'ate' | 'other' | null;
}

/** A drag shorter than this (px) is a tap. */
const TAP_SLOP = 8;

/** The pet's plate: what it asks for in English, and the foods to tap or drag to it. */
export function PetFeeding({ name, pantry, gems, onOffer, onBuy, answer }: Props) {
  const [drag, setDrag] = useState<{ id: FoodId; x: number; y: number } | null>(null);
  const start = useRef<{ x: number; y: number } | null>(null);
  const dragged = useRef(false);
  const sentence = pantry.want ? requestSentence(pantry.want) : null;

  function down(e: PointerEvent<HTMLButtonElement>) {
    start.current = { x: e.clientX, y: e.clientY };
    dragged.current = false;
    e.currentTarget.setPointerCapture(e.pointerId);
  }

  function move(e: PointerEvent, id: FoodId) {
    const from = start.current;
    if (!from) return;
    if (!dragged.current && Math.hypot(e.clientX - from.x, e.clientY - from.y) < TAP_SLOP) return;
    dragged.current = true;
    setDrag({ id, x: e.clientX, y: e.clientY });
  }

  function up(e: PointerEvent, id: FoodId) {
    start.current = null;
    setDrag(null);
    if (dragged.current && document.elementFromPoint(e.clientX, e.clientY)?.closest('.pet-hero .pet-avatar')) {
      onOffer(id);
    }
  }

  return (
    <section className="pet-feeding" aria-label={`להאכיל את ${name}`}>
      {sentence ? (
        <div className="pet-request">
          <p lang="en" dir="ltr">
            {sentence}
          </p>
          {canSpeak && (
            <button type="button" className="speak-btn" onClick={() => speak(sentence)} aria-label="השמעת הבקשה">
              <Icon name="volume-2" />
            </button>
          )}
        </div>
      ) : (
        <p className="muted">הצלחת ריקה. כל שיעור מביא מאכל, ושיעור בלי טעויות מביא גם עוגייה.</p>
      )}
      <p className="pet-answer" role="status">
        {answer === 'ate' ? 'יאמי! תודה!' : answer === 'other' ? `${name} מחייכת. הקשיבו שוב ונסו עוד פעם.` : ''}
      </p>
      <ul className="pet-foods">
        {FOODS.map((food) => (
          <li key={food.id}>
            <button
              type="button"
              className={`pet-food${pantry.stock[food.id] ? '' : ' out'}`}
              disabled={!sentence}
              aria-label={`לתת ${food.name} (יש ${pantry.stock[food.id]})`}
              onPointerDown={down}
              onPointerMove={(e) => move(e, food.id)}
              onPointerUp={(e) => up(e, food.id)}
              onPointerCancel={() => {
                start.current = null;
                setDrag(null);
              }}
              // A click with no drag before it: a tap, or the keyboard.
              onClick={() => {
                if (!dragged.current) onOffer(food.id);
                dragged.current = false;
              }}
            >
              <img src={tigerLayer(food.id)} alt="" draggable={false} />
              <span className="pet-food-count" aria-hidden="true">
                {pantry.stock[food.id]}
              </span>
            </button>
            <button
              type="button"
              className="pet-food-buy"
              disabled={gems < food.gems}
              onClick={() => onBuy(food.id)}
              aria-label={`לקנות ${food.name} ב־${food.gems} יהלומים`}
            >
              <Icon name="gem" /> {food.gems}
            </button>
          </li>
        ))}
      </ul>
      {drag && (
        <img className="pet-food-ghost" src={tigerLayer(drag.id)} alt="" style={{ left: drag.x, top: drag.y }} />
      )}
    </section>
  );
}
