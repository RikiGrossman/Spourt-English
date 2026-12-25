import { useState, type CSSProperties } from 'react';
import { homeItem } from '../../lib/pet-home';
import { accessoryById, hasAbility, petLook, STAGES, type PetState } from '../../lib/pet';
import { TigerPet } from './TigerPet';

interface Props {
  pet: PetState;
  xp: number;
  size?: 'small' | 'medium' | 'large';
  /** From stage 3 a tap makes the pet do a trick. */
  interactive?: boolean;
  /** A reaction to food: eating it, or just smiling. `n` restarts it. */
  mood?: { kind: 'eat' | 'smile'; n: number } | null;
  /** Play the hatching once. */
  hatching?: boolean;
}

/** The tiger is drawn; premium designs and the other species are still emoji. */
export const isDrawn = (pet: PetState) => pet.species === 'tiger' && !pet.design;

/** The pet as it looks now: stage, glow color, premium traits and worn accessories. */
export function PetAvatar({ pet, xp, size = 'medium', interactive = false, mood, hatching }: Props) {
  const look = petLook(pet, xp);
  const [trick, setTrick] = useState(0);
  const canTrick = interactive && hasAbility(xp, 'tricks');
  const worn = (['head', 'face', 'neck'] as const)
    .map((slot) => pet.worn[slot] && accessoryById(pet.worn[slot]!))
    .filter((a) => !!a);
  const outfit = pet.home.outfit ? homeItem(pet.home.outfit) : undefined;
  const label = `${pet.name} – ${STAGES[look.stage].name}${worn.length ? `, עם ${worn.map((a) => a.name).join(', ')}` : ''}${outfit && look.stage > 0 ? `, לובשת ${outfit.name}` : ''}`;
  const drawn = isDrawn(pet);
  const className = `pet-avatar ${size} stage-${look.stage}${drawn ? ' drawn' : ''}${trick ? ` trick-${trick % 3}` : ''}${mood ? ` ${mood.kind}` : ''}`;
  const style = { '--pet-color': look.color } as CSSProperties;
  const body = (
    <>
      <span className="pet-glow" aria-hidden="true" />
      {look.traits.map((icon, i) => (
        <span key={i} className={`pet-trait t${i}`} aria-hidden="true">
          {icon}
        </span>
      ))}
      {drawn ? (
        <TigerPet
          // A new reaction starts the animations over.
          key={mood?.n ?? 0}
          stage={look.stage}
          neck={pet.worn.neck}
          face={pet.worn.face}
          head={pet.worn.head}
          outfit={pet.home.outfit ?? undefined}
          still={size === 'small'}
          hatching={hatching && !mood}
        />
      ) : (
        <>
          <span className="pet-body" aria-hidden="true">
            {look.emoji}
          </span>
          {look.stage > 0 && outfit && (
            <span className="pet-acc body" aria-hidden="true">
              {outfit.icon}
            </span>
          )}
          {look.stage > 0 &&
            worn.map((a) => (
              <span key={a.id} className={`pet-acc ${a.slot}`} aria-hidden="true">
                {a.icon}
              </span>
            ))}
        </>
      )}
    </>
  );
  if (canTrick) {
    return (
      <button
        type="button"
        className={className}
        style={style}
        aria-label={`${label}. הקישו לטריק`}
        onClick={() => setTrick((n) => n + 1)}
      >
        {body}
      </button>
    );
  }
  return (
    <div className={className} style={style} role="img" aria-label={label}>
      {body}
    </div>
  );
}
