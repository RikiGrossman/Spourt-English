import type { Unit } from '../../types';

/** Unit 18 (B1): used to, the past continuous, relative clauses, the passive and opinions. Same rules as the other units (see README.md). */
export const unit18: Unit = {
  id: 'u18',
  title: 'יחידה 18: פעם והיום',
  description: 'הרגלים מהעבר, סיפורים ותיאורים',
  color: '#087f5b',
  level: 'B1',
  intro: {
    tip: 'הרגל שהיה ונגמר: [[used to]] + פועל בסיס: [[I used to live in Haifa]]. פעולה שנמשכה ופתאום משהו קרה: [[I was cooking when you called]].',
    goals: ['לספר מה היה פעם', 'לספר מה קרה תוך כדי', 'לתאר אדם או דבר במשפט אחד'],
  },
  lessons: [
    {
      id: 'u18l1',
      title: 'פעם הייתי',
      tip: '[[used to]] מתאר מצב או הרגל מהעבר שכבר לא קיים. בשאלה: [[Did you use to…?]].',
      words: [
        { en: 'used to', he: 'נהג (בעבר)', sound: 'יוּסְט טוּ' },
        { en: 'grow up', he: 'לגדול', sound: 'גְּרוֹ אָפּ' },
        { en: 'village', he: 'כפר', sound: 'וִילִיגְ׳' },
        { en: 'neighbor', he: 'שכן', sound: 'נֵייבֶּר' },
        { en: 'quite', he: 'די', sound: 'קְוַוייְט' },
      ],
      sentences: [
        { en: 'I used to live in a village', he: 'פעם גרתי בכפר', errors: ['E18'] },
        { en: 'She used to be quite shy', he: 'פעם היא הייתה די ביישנית', errors: ['E18'] },
        { en: 'Where did you grow up?', he: 'איפה גדלת?', errors: ['E14', 'E16'] },
        { en: 'We used to play with our neighbors', he: 'פעם שיחקנו עם השכנים שלנו', errors: ['E18'] },
      ],
    },
    {
      id: 'u18l2',
      title: 'בדיוק כש…',
      tip: 'פעולה ארוכה: [[was]] / [[were]] + [[ing]]. מה שקטע אותה: עבר פשוט. [[while]] = בזמן ש.',
      words: [
        { en: 'while', he: 'בזמן ש', sound: 'וַוייְל' },
        { en: 'suddenly', he: 'פתאום', sound: 'סָאדֶנְלִי' },
        { en: 'accident', he: 'תאונה', sound: 'אֶקְסִידֶנְט' },
        { en: 'ring', he: 'לצלצל', sound: 'רִינְג' },
        { en: 'fell', he: 'נפל', sound: 'פֶל' },
      ],
      sentences: [
        { en: 'I was sleeping when you called', he: 'ישנתי כשהתקשרת', errors: ['E17'] },
        { en: 'While we were eating, the phone rang', he: 'בזמן שאכלנו, הטלפון צלצל', errors: ['E17'] },
        { en: 'Suddenly the lights went out', he: 'פתאום כבו האורות', errors: ['E24'] },
        { en: 'What were you doing at eight?', he: 'מה עשית בשמונה?', errors: ['E14', 'E17'] },
      ],
    },
    {
      id: 'u18l3',
      title: 'האיש ש…',
      tip: 'מחברים משפטים עם [[who]] (אנשים) ו־[[that]] (דברים): [[the man who lives here]]. לא חוזרים על [[he]].',
      words: [
        { en: 'which', he: 'אשר', sound: 'וִויצ׳' },
        { en: 'someone', he: 'מישהו', sound: 'סָאמְוָואן' },
        { en: 'something', he: 'משהו', sound: 'סָאמְתִ׳ינְג' },
        { en: 'borrow', he: 'לשאול (לקחת בהשאלה)', sound: 'בּוֹרוֹ' },
        { en: 'lend', he: 'להשאיל', sound: 'לֶנְד' },
      ],
      sentences: [
        { en: 'She is the woman who helped me', he: 'היא האישה שעזרה לי', errors: ['E18'] },
        { en: 'This is the book that I borrowed', he: 'זה הספר שלקחתי בהשאלה', errors: ['E18'] },
        { en: 'I know someone who speaks Japanese', he: 'אני מכיר מישהו שמדבר יפנית', heAlt: ['אני מכירה מישהו שמדבר יפנית'], errors: ['E7'] },
        { en: 'Can you lend me something to read?', he: 'אפשר לקבל ממך משהו לקרוא?', errors: ['E8'] },
      ],
    },
    {
      id: 'u18l4',
      title: 'נבנה, נכתב, נעשה',
      tip: 'כשחשוב מה נעשה ולא מי עשה: [[be]] + צורה שלישית: [[The house was built in 1990]].',
      words: [
        { en: 'built', he: 'נבנה', sound: 'בִּילְט' },
        { en: 'written', he: 'נכתב', sound: 'רִיטֶן' },
        { en: 'wood', he: 'עץ (חומר)', sound: 'ווּד' },
        { en: 'invented', he: 'הומצא', sound: 'אִינְוֶנְטֶד' },
        { en: 'century', he: 'מאה (שנים)', sound: 'סֶנְצֶ׳רִי' },
      ],
      sentences: [
        { en: 'This bridge was built last century', he: 'הגשר הזה נבנה במאה הקודמת', errors: ['E1'] },
        { en: 'The book was written in Hebrew', he: 'הספר נכתב בעברית', errors: ['E1'] },
        { en: 'These chairs are made of wood', he: 'הכיסאות האלה עשויים מעץ', errors: ['E1', 'E15'] },
        { en: 'When was the telephone invented?', he: 'מתי הומצא הטלפון?', errors: ['E14'] },
      ],
    },
    {
      id: 'u18l5',
      title: 'מה דעתך?',
      tip: 'דעה: [[I think that]], [[In my opinion]]. הסכמה: [[I agree]] (בלי [[am]]).',
      words: [
        { en: 'opinion', he: 'דעה', sound: 'אוֹפִּינְיוֹן' },
        { en: 'agree', he: 'להסכים', sound: 'אַגְרִי' },
        { en: 'although', he: 'למרות ש', sound: 'אוֹלְדּ׳וֹ' },
        { en: 'however', he: 'עם זאת', sound: 'הַאוּאֶבֶר' },
        { en: 'reason', he: 'סיבה', sound: 'רִיזֶן' },
      ],
      sentences: [
        { en: 'In my opinion, this film is boring', he: 'לדעתי, הסרט הזה משעמם', errors: ['E25', 'E15'] },
        { en: 'I agree with you', he: 'אני מסכים איתך', heAlt: ['אני מסכימה איתך'], errors: ['E18'] },
        { en: 'Although it was late, we stayed', he: 'למרות שהיה מאוחר, נשארנו', errors: ['E1'] },
        { en: 'What is the reason for that?', he: 'מה הסיבה לזה?', alt: ["What's the reason for that"], errors: ['E14', 'E15'] },
      ],
    },
  ],
};
