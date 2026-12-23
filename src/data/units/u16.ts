import type { Unit } from '../../types';

/** Unit 16 (B1): the present perfect for experiences, news and duration. Same rules as the other units (see README.md). */
export const unit16: Unit = {
  id: 'u16',
  title: 'יחידה 16: חוויות',
  description: 'מה כבר עשיתם בחיים, ומאז מתי',
  color: '#c2255c',
  level: 'B1',
  intro: {
    tip: 'מדברים על ניסיון בחיים עם [[have]] / [[has]] + צורה שלישית של הפועל: [[I have been to London]]. כשאומרים מתי זה קרה ([[yesterday]], [[last year]]) עוברים לעבר פשוט.',
    goals: ['לספר על חוויות', 'להגיד מה כבר קרה ומה עדיין לא', 'להגיד כמה זמן משהו נמשך'],
  },
  lessons: [
    {
      id: 'u16l1',
      title: 'היית פעם…?',
      tip: 'שואלים [[Have you ever]] + צורה שלישית: [[Have you ever seen snow?]]. עונים [[Yes, I have]] או [[No, never]].',
      words: [
        { en: 'ever', he: 'אי פעם', sound: 'אֶבֶר' },
        { en: 'been', he: 'היה (צורה שלישית)', sound: 'בִּין' },
        { en: 'seen', he: 'ראה (צורה שלישית)', sound: 'סִין' },
        { en: 'eaten', he: 'אכל (צורה שלישית)', sound: 'אִיטֶן' },
        { en: 'adventure', he: 'הרפתקה', sound: 'אַדְוֶנְצֶ׳ר' },
      ],
      sentences: [
        { en: 'Have you ever been to London?', he: 'היית פעם בלונדון?', errors: ['E8', 'E14'] },
        { en: 'I have never seen snow', he: 'אף פעם לא ראיתי שלג', alt: ["I've never seen snow"], errors: ['E9'] },
        { en: 'She has eaten sushi', he: 'היא כבר אכלה סושי', errors: ['E7'] },
        { en: 'I have been to Eilat twice', he: 'הייתי באילת פעמיים', alt: ["I've been to Eilat twice"], errors: ['E3'] },
      ],
    },
    {
      id: 'u16l2',
      title: 'כבר ועדיין לא',
      tip: '[[already]] בא לפני הפועל: [[I have already finished]]. [[yet]] בא בסוף, בשלילה ובשאלה: [[I have not finished yet]].',
      words: [
        { en: 'already', he: 'כבר', sound: 'אוֹלְרֶדִי' },
        { en: 'yet', he: 'עדיין', sound: 'יֶט' },
        { en: 'just', he: 'הרגע', sound: 'גָ׳אסְט' },
        { en: 'done', he: 'עשה (צורה שלישית)', sound: 'דָאן' },
        { en: 'task', he: 'מטלה', sound: 'טָסְק' },
      ],
      sentences: [
        { en: 'I have already done my homework', he: 'כבר הכנתי שיעורי בית', alt: ["I've already done my homework"], errors: ['E3'] },
        { en: 'He has just arrived', he: 'הוא הרגע הגיע', alt: ["He's just arrived"], errors: ['E7'] },
        { en: 'Have you finished the task yet?', he: 'כבר סיימת את המטלה?', errors: ['E8'] },
        { en: 'We have not eaten yet', he: 'עוד לא אכלנו', alt: ["We haven't eaten yet"], errors: ['E1'] },
      ],
    },
    {
      id: 'u16l3',
      title: 'מאז וכבר שנתיים',
      tip: 'משהו שהתחיל בעבר ונמשך: [[for]] + משך זמן ([[for two years]]), [[since]] + נקודת התחלה ([[since Monday]]).',
      words: [
        { en: 'since', he: 'מאז', sound: 'סִינְס' },
        { en: 'lived', he: 'גר (בעבר)', sound: 'לִיבְד' },
        { en: 'known', he: 'הכיר (צורה שלישית)', sound: 'נוֹאוּן' },
        { en: 'long', he: 'הרבה זמן', sound: 'לוֹנְג' },
        { en: 'childhood', he: 'ילדות', sound: 'צָ׳יְילְדְהוּד' },
      ],
      sentences: [
        { en: 'I have lived here for two years', he: 'אני גר כאן כבר שנתיים', heAlt: ['אני גרה כאן כבר שנתיים'], alt: ["I've lived here for two years"], errors: ['E26'] },
        { en: 'She has worked there since May', he: 'היא עובדת שם מאז מאי', errors: ['E26', 'E7'] },
        { en: 'How long have you known him?', he: 'כמה זמן את מכירה אותו?', heAlt: ['כמה זמן אתה מכיר אותו?'], errors: ['E26', 'E14'] },
        { en: 'I have loved music since childhood', he: 'אני אוהב מוזיקה מאז הילדות', heAlt: ['אני אוהבת מוזיקה מאז הילדות'], errors: ['E26'] },
      ],
    },
    {
      id: 'u16l4',
      title: 'קרה או קורה?',
      tip: 'בלי זמן מוגדר: [[I have lost my key]] (ועדיין אין אותו). עם זמן מוגדר: [[I lost it yesterday]].',
      words: [
        { en: 'stolen', he: 'נגנב', sound: 'סְטוֹלֶן' },
        { en: 'found', he: 'מצא', sound: 'פַאוּנְד' },
        { en: 'wallet', he: 'ארנק', sound: 'ווֹלֶט' },
        { en: 'recently', he: 'לאחרונה', sound: 'רִיסֶנְטְלִי' },
        { en: 'happened', he: 'קרה', sound: 'הֶפֶּנְד' },
      ],
      sentences: [
        { en: 'I have lost my wallet', he: 'איבדתי את הארנק שלי', alt: ["I've lost my wallet"], errors: ['E3'] },
        { en: 'I found it last night', he: 'מצאתי אותו אתמול בלילה', errors: ['E16'] },
        { en: 'What has happened to your phone?', he: 'מה קרה לטלפון שלך?', errors: ['E14'] },
        { en: 'Someone has stolen my bike', he: 'מישהו גנב את האופניים שלי', errors: ['E7'] },
      ],
    },
    {
      id: 'u16l5',
      title: 'הישגים',
      tip: 'מספרים על הצלחות עם [[have]]: [[I have learned a lot]]. ו־[[how many times]] שואל כמה פעמים.',
      words: [
        { en: 'achievement', he: 'הישג', sound: 'אַצִ׳יבְמֶנְט' },
        { en: 'improve', he: 'להשתפר', sound: 'אִימְפְּרוּב' },
        { en: 'succeed', he: 'להצליח', sound: 'סַקְסִיד' },
        { en: 'proud', he: 'גאה', sound: 'פְּרַאוּד' },
        { en: 'times', he: 'פעמים', sound: 'טַיימְז' },
      ],
      sentences: [
        { en: 'My English has improved a lot', he: 'האנגלית שלי השתפרה מאוד', errors: ['E7', 'E23'] },
        { en: 'I am proud of my achievement', he: 'אני גאה בהישג שלי', alt: ["I'm proud of my achievement"], errors: ['E1', 'E15'] },
        { en: 'How many times have you tried?', he: 'כמה פעמים ניסית?', errors: ['E14'] },
        { en: 'We have learned a lot this year', he: 'למדנו הרבה השנה', alt: ["We've learned a lot this year"], errors: ['E23'] },
      ],
    },
  ],
};
