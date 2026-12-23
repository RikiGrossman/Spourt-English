import type { Unit } from '../../types';

/** Unit 17 (B1): the first conditional, advice, possibility and obligation. Same rules as the other units (see README.md). */
export const unit17: Unit = {
  id: 'u17',
  title: 'יחידה 17: אם ואז',
  description: 'תנאים, עצות ואיכות הסביבה',
  color: '#5f3dc4',
  level: 'B1',
  intro: {
    tip: 'כשמדברים על מה שיקרה: [[If]] + הווה, ואז [[will]]: [[If it rains, I will stay home]]. אחרי [[if]] לא שמים [[will]].',
    goals: ['להגיד מה יקרה אם…', 'לתת עצה', 'להגיד מה אולי יקרה'],
  },
  lessons: [
    {
      id: 'u17l1',
      title: 'אם ירד גשם',
      tip: 'אחרי [[if]] ו־[[when]] בא הווה, גם כשמדברים על העתיד: [[If you study, you will pass]].',
      words: [
        { en: 'if', he: 'אם', sound: 'אִיף' },
        { en: 'pass', he: 'לעבור (מבחן)', sound: 'פֶּס' },
        { en: 'fail', he: 'להיכשל', sound: 'פֵייל' },
        { en: 'result', he: 'תוצאה', sound: 'רִיזָאלְט' },
        { en: 'forecast', he: 'תחזית', sound: 'פוֹרְקָאסְט' },
      ],
      sentences: [
        { en: 'If it rains, we will stay home', he: 'אם ירד גשם, נישאר בבית', alt: ["If it rains we'll stay home"], errors: ['E17'] },
        { en: 'If you study, you will pass', he: 'אם תלמדי, תעברי', heAlt: ['אם תלמד, תעבור'], errors: ['E17'] },
        { en: 'I will call you when I arrive', he: 'אתקשר אליך כשאגיע', alt: ["I'll call you when I arrive"], errors: ['E17'] },
        { en: 'If I fail, I will try again', he: 'אם אכשל, אנסה שוב', errors: ['E17'] },
      ],
    },
    {
      id: 'u17l2',
      title: 'כדאי לך',
      tip: 'עצה: [[You should]] + פועל בסיס, בלי [[to]]. גם [[had better]]: [[You had better hurry]].',
      words: [
        { en: 'advice', he: 'עצה', sound: 'אַדְוַויְיס' },
        { en: 'had better', he: 'עדיף ש', sound: 'הֶד בֶּטֶר' },
        { en: 'relax', he: 'להירגע', sound: 'רִילֶקְס' },
        { en: 'hurry', he: 'למהר', sound: 'הָארִי' },
        { en: 'worry', he: 'לדאוג', sound: 'וָוארִי' },
      ],
      sentences: [
        { en: 'You should rest today', he: 'כדאי לך לנוח היום', errors: ['E27'] },
        { en: 'You should not worry so much', he: 'לא כדאי לך לדאוג כל כך', alt: ["You shouldn't worry so much"], errors: ['E27', 'E23'] },
        { en: 'Can you give me some advice?', he: 'אפשר לקבל ממך עצה?', errors: ['E8'] },
        { en: 'We had better hurry', he: 'כדאי שנמהר', alt: ["We'd better hurry"], errors: ['E27'] },
      ],
    },
    {
      id: 'u17l3',
      title: 'אולי',
      tip: '[[might]] = אולי, עם פועל בסיס: [[It might snow]]. לא אומרים [[might to]].',
      words: [
        { en: 'might', he: 'אולי (יקרה)', sound: 'מַייט' },
        { en: 'probably', he: 'כנראה', sound: 'פְּרוֹבַּבְּלִי' },
        { en: 'possible', he: 'אפשרי', sound: 'פּוֹסִבְּל' },
        { en: 'decide', he: 'להחליט', sound: 'דִיסַייְד' },
        { en: 'perhaps', he: 'ייתכן', sound: 'פֶּרְהֶפְּס' },
      ],
      sentences: [
        { en: 'It might be cold tonight', he: 'אולי יהיה קר הלילה', errors: ['E27'] },
        { en: 'She will probably come later', he: 'היא כנראה תבוא מאוחר יותר', alt: ["She'll probably come later"], errors: ['E27'] },
        { en: 'I have not decided yet', he: 'עוד לא החלטתי', alt: ["I haven't decided yet"], errors: ['E3'] },
        { en: 'Is it possible to pay later?', he: 'אפשר לשלם מאוחר יותר?', errors: ['E1'] },
      ],
    },
    {
      id: 'u17l4',
      title: 'שומרים על הסביבה',
      tip: 'הצעות: [[We should]] + פועל, או [[Let us]]. ו־[[too much]] = יותר מדי.',
      words: [
        { en: 'environment', he: 'סביבה', sound: 'אִנְוַויְרֶנְמֶנְט' },
        { en: 'recycle', he: 'למחזר', sound: 'רִיסַייְקְל' },
        { en: 'waste', he: 'לבזבז', sound: 'וֵוייסְט' },
        { en: 'plastic', he: 'פלסטיק', sound: 'פְּלֶסְטִיק' },
        { en: 'protect', he: 'להגן', sound: 'פְּרוֹטֶקְט' },
      ],
      sentences: [
        { en: 'We should protect the environment', he: 'כדאי שנגן על הסביבה', errors: ['E3', 'E27'] },
        { en: 'If we recycle, we will waste less', he: 'אם נמחזר, נבזבז פחות', errors: ['E17'] },
        { en: 'People use too much plastic', he: 'אנשים משתמשים ביותר מדי פלסטיק', errors: ['E23'] },
        { en: 'Do not waste water', he: 'אל תבזבזו מים', alt: ["Don't waste water"], errors: ['E8'] },
      ],
    },
    {
      id: 'u17l5',
      title: 'חייבים או לא חייבים',
      tip: '[[have to]] = חייבים, [[do not have to]] = לא חייבים, [[must not]] = אסור.',
      words: [
        { en: 'rule', he: 'כלל', sound: 'רוּל' },
        { en: 'allowed', he: 'מותר', sound: 'אַלַאוּד' },
        { en: 'helmet', he: 'קסדה', sound: 'הֶלְמֶט' },
        { en: 'license', he: 'רישיון', sound: 'לַייסֶנְס' },
        { en: 'unless', he: 'אלא אם', sound: 'אַנְלֶס' },
      ],
      sentences: [
        { en: 'You have to wear a helmet', he: 'חייבים לחבוש קסדה', errors: ['E27', 'E2'] },
        { en: 'You do not have to come', he: 'את לא חייבת לבוא', heAlt: ['אתה לא חייב לבוא'], alt: ["You don't have to come"], errors: ['E27'] },
        { en: 'Are we allowed to sit here?', he: 'מותר לנו לשבת כאן?', errors: ['E1', 'E8'] },
        { en: 'I will not go unless you come', he: 'לא אלך אלא אם תבואי', heAlt: ['לא אלך אלא אם תבוא'], alt: ["I won't go unless you come"], errors: ['E17'] },
      ],
    },
  ],
};
