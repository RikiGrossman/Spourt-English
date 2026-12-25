import type { CSSProperties } from 'react';
import { TIGER_AGES, tigerLayer } from './tiger-layers';

interface Props {
  stage: number;
  /** Worn accessory ids, by the slot they sit in. */
  neck?: string;
  face?: string;
  head?: string;
  outfit?: string;
  /** A small picture: no blinking or moving. */
  still?: boolean;
  /** Play the hatching once. */
  hatching?: boolean;
}

/** Where the head turns (the neck) and the mouth is, in % of the canvas, for each age. */
const PIVOTS = [
  { neck: 52, mouth: 45 },
  { neck: 46, mouth: 38 },
  { neck: 42, mouth: 34 },
  { neck: 44, mouth: 36 },
];

export function TigerPet({ stage, neck, face, head, outfit, still = false, hatching = false }: Props) {
  if (stage === 0) {
    return (
      <span className="tiger egg" aria-hidden="true">
        <span className="tiger-shadow" />
        <img src={tigerLayer('egg')} alt="" draggable={false} />
      </span>
    );
  }
  const age = TIGER_AGES[stage - 1];
  const pivot = PIVOTS[stage - 1];
  const layer = (name: string, className = '') => (
    <img className={className} src={tigerLayer(`${age}-${name}`)} alt="" draggable={false} />
  );
  return (
    <span
      className={`tiger${still ? ' still' : ''}${hatching ? ' hatching' : ''}`}
      style={{ '--neck': `${pivot.neck}%`, '--mouth': `${pivot.mouth}%` } as CSSProperties}
      aria-hidden="true"
    >
      <span className="tiger-shadow" />
      <span className="tiger-all">
        {/* Behind everything, so a hat covers it. */}
        {stage === 4 && <img src={tigerLayer('halo')} alt="" draggable={false} />}
        {layer('tail', 'tiger-tail')}
        <span className="tiger-trunk">
          {layer('body')}
          {outfit && layer(outfit)}
          {neck && layer(neck)}
        </span>
        <span className="tiger-head">
          {layer('head')}
          {!still && layer('blink', 'tiger-lids')}
          {face && layer(face)}
          {head && layer(head)}
        </span>
      </span>
      {hatching && <img className="tiger-shell" src={tigerLayer('cracked')} alt="" draggable={false} />}
      {!still && (
        <span className="tiger-crumbs">
          <i />
          <i />
          <i />
          <i />
          <i />
        </span>
      )}
    </span>
  );
}
