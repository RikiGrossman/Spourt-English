# פרסום ב־Google Play – רשימת הכנה

המסמך מרכז את מה שצריך כדי לפרסם את Baktana English ב־Google Play (פרסום ציבורי): מה כבר מוכן בקוד, מה נשאר לעשות ידנית, ותשובות מוכנות לטפסים של Play Console. עודכן ב־23 בדצמבר 2026.
App Store (אייפון) הוא שלב נפרד בהמשך (ראו בסוף).

## מה מוכן בקוד

| דרישה | איפה |
|---|---|
| **מחיקת חשבון מתוך האפליקציה** (חובה כשיש הרשמה) | פרופיל ← "מחיקת החשבון", עם אימות סיסמה. שרת: `DELETE /api/me` ([api.md](api.md)). Supabase: `delete_my_account()` ([supabase.md](supabase.md#מחיקת-חשבון)) |
| **קישור למחיקת חשבון מחוץ לאפליקציה** (Play מבקשת URL) | `privacy.html#delete` באתר |
| **מדיניות פרטיות ותנאי שימוש** | `public/privacy.html`, `public/terms.html`. הם מתפרסמים עם האתר ומקושרים מהפרופיל ומטופס ההרשמה |
| **בלי `REQUEST_INSTALL_PACKAGES`** בגרסה לחנות | flavor `play` ([android.md](android.md)) |
| **Android App Bundle חתום** (`.aab`) | `.github/workflows/android.yml` בונה אותו כשסודות מפתח ההעלאה מוגדרים |
| **targetSdk עדכני** | 36 (`android/variables.gradle`) |
| **דיווח על תשובת AI** (חובה לפי [מדיניות התוכן שנוצר ב־AI](https://support.google.com/googleplay/android-developer/answer/13985936)) | בשיחה, בסיכום השיחה ובמעצב חיית המחמד. הדיווחים בטבלה `ai_reports` ב־Supabase |
| **Play Billing Library 8.3.0** ואימות רכישה בשרת | [subscriptions.md](subscriptions.md#בדיקה-חוזרת-לפני-הפרסום-23-בדצמבר-2026) |

## מה נשאר לעשות (בסדר הזה)

### 1. להשלים פרטים בדפי המשפט
- כתובת ליצירת קשר בדפים: `r0583288673@gmail.com` (מופיעה גם בסעיף 6 של `privacy.html` ובסוף `terms.html`). אם מחליפים אותה, מעדכנים בשני הקבצים, ב־`docs/legal-premium-draft.md` ובדף החנות (`store-assets/listing.md`).
- כדאי שעורך דין יעבור על הדפים, במיוחד אם יתווספו תשלומים או פרסומות. הם נכתבו לפי מה שהאפליקציה עושה היום, אבל הם לא ייעוץ משפטי.

### 2. קהל היעד – הוחלט: 13 ומעלה
ב־Play Console ‏(App content ← Target audience and content) מסמנים רק את קבוצות הגיל **13–15, 16–17 ו־18+**, ועונים No על "Could your app unintentionally appeal to children?" אם דף החנות לא מכוון לילדים.
דפי הפרטיות והתנאים כבר אומרים שהשירות מיועד לגיל 13 ומעלה. בדף החנות (צילומי מסך, תיאור, גרפיקה) נמנעים מניסוחים כמו "לילדים" ומדמויות או סגנון שנראים מכוונים לילדים, אחרת גוגל עלולה לסווג את האפליקציה מחדש תחת מדיניות Families.

לשם השוואה, אם נרצה בעתיד לפנות גם לילדים:

| בחירה | משמעות |
|---|---|
| **13 ומעלה** (הבחירה הנוכחית) | הכי פשוט. צריך להימנע מעיצוב שנראה "מכוון לילדים" בדף החנות |
| **כולל ילדים מתחת ל־13** | חלה מדיניות Families: דרישות על איסוף מידע מילדים, פרסומות רק מספקים מאושרים, ובדרך כלל גם מסך גיל לפני הרשמה. מאפשר להופיע בלשונית "ילדים" ובתוכנית Teacher Approved |

מעבר לילדים ידרוש עוד עבודה בקוד (מסך גיל, ואולי חסימת הרשמה מתחת לגיל מסוים), ועדיף להחליט עליו לפני שמוסיפים פרסומות.

### 3. לעדכן את Supabase
מיזוג ל־`main` מריץ את `.github/workflows/supabase.yml`, שמריץ את `schema.sql` (כולל הטבלה החדשה `ai_reports`) ופורס את ה־Edge Functions. אחרי המיזוג בודקים ב־GitHub ← Actions שהריצה "Supabase" עברה. אם אין את הסוד `SUPABASE_ACCESS_TOKEN`, מריצים ידנית את `schema.sql` ב־SQL Editor ופורסים את `call-turn` ([supabase.md](supabase.md)).

### 4. ליצור מפתח העלאה ולשמור אותו ב־GitHub
מריצים פעם אחת במחשב (צריך Java):

```bash
keytool -genkeypair -v -keystore upload.jks -alias upload -keyalg RSA -keysize 2048 -validity 10000
base64 -w0 upload.jks > upload.jks.b64   # במק: base64 -i upload.jks -o upload.jks.b64
```

ב־GitHub: ‏Settings ← Secrets and variables ← Actions ← New repository secret:

| סוד | ערך |
|---|---|
| `ANDROID_UPLOAD_KEYSTORE_BASE64` | התוכן של `upload.jks.b64` |
| `ANDROID_KEYSTORE_PASSWORD` | הסיסמה שבחרתם ל־keystore |
| `ANDROID_KEY_ALIAS` | `upload` |
| `ANDROID_KEY_PASSWORD` | סיסמת המפתח (בדרך כלל אותה סיסמה) |

**שומרים את `upload.jks` והסיסמה במקום בטוח מחוץ ל־repo** (למשל במנהל סיסמאות), ולא מעלים אותם ל־git. ב־Play App Signing גוגל מחזיקה את מפתח החתימה הסופי, ואם מפתח ההעלאה אובד אפשר לבקש ממנה לאפס אותו.

מהדחיפה הבאה ל־`main` (או בהרצה ידנית של ה־workflow ‏Android APK), הקובץ `BaktanaEnglish-play-bundle` (‏`app-play-release.aab`) מופיע ב־Artifacts של הריצה.
אותו קובץ מצורף גם לגרסה `android-latest` בשם `BaktanaEnglish-play.aab`: https://github.com/RikiGrossman/baktana-english/releases/download/android-latest/BaktanaEnglish-play.aab. הקישור עובד גם מהטלפון, ובלי zip. שימו לב שהגרסה ציבורית, כך שגם ה־`.aab` זמין לכל מי שמכיר את הקישור (הוא חתום במפתח ההעלאה, אבל המפתח עצמו לא כלול בו).

> **שימו לב:** ה־APK מ־GitHub (`com.baktana.english.sideload`) וגרסת Play (`com.baktana.english`) הן שתי אפליקציות נפרדות בטלפון: מזהה שונה ומפתח חתימה שונה. אפשר להתקין את שתיהן, אבל ההתקדמות לא עוברת ביניהן לבד. מי שעובר ל־Play צריך חשבון מסונכרן כדי לשמור את ההתקדמות, ואז יכול להסיר את ה־APK.

### 5. חשבון ארגוני ב־Play Console
החשבון עובר לחשבון ארגוני. מה לבדוק:
- **12 בודקים במשך 14 יום:** [הדף של Google](https://support.google.com/googleplay/android-developer/answer/14151465) מדבר על חשבונות אישיים, **אבל לפי תשובה של תמיכת Google Play מ־18 בדצמבר 2026, אפליקציה שנוצרה בחשבון האישי ממשיכה לדרוש בדיקה סגורה גם אחרי ההפיכה לארגוני.** לכן מתכננים לפי ההנחה שהדרישה חלה (התוכנית בסעיף 6א).
- חשבון ארגוני דורש מספר D-U-N-S ואימות הארגון, ופרטי הקשר של הארגון מוצגים בדף החנות.
- לוודא שפרופיל התשלומים והמינוי `premium` נשארו פעילים אחרי המעבר.
- **שם המפתח:** מדיניות הפרטיות צריכה להזכיר את שם המפתח או האפליקציה כפי שהם מופיעים בחנות. אם שם הארגון יופיע בחנות, מוסיפים אותו לראש `privacy.html` ו־`terms.html`.

### 6. ליצור את האפליקציה ולהעלות
1. האפליקציה כבר קיימת ב־Play Console עם מזהה החבילה `com.baktana.english` ([subscriptions.md](subscriptions.md)). שם: `Baktana English: לומדים אנגלית`.
2. מעלים את ה־`.aab` החדש קודם לבדיקה פנימית או סגורה, ובודקים במכשיר את הרשימה שבסוף המסמך.
3. Production ← Create new release, ובוחרים את המדינות.

### 6א. תוכנית לבדיקה הסגורה (14 יום)
Google בודקת לא רק כמה בודקים נרשמו, אלא אם הם באמת השתמשו, אם נאסף משוב ואם יצאו עדכונים בעקבותיו.

**לפני ההתחלה**
- [ ] מגייסים 15–20 בודקים (כדי שיישארו לפחות 12 גם אם חלק נושרים), עם אנדרואיד וחשבון Google.
- [ ] שולחים הוראות קצרות: להצטרף בקישור, להתקין מ־Play, לא להסיר במשך 14 יום, ולתרגל כמה דקות כמעט כל יום.
- [ ] פותחים ערוץ משוב אחד (קבוצת WhatsApp או טופס) וטבלה: תאריך, בודק/ת, מה נאמר, מה תוקן ובאיזו גרסה.

**במהלך 14 הימים**

| ימים | משימה לבודקים | אצלנו |
|---|---|---|
| 1–3 | הרשמה, מבחן מיקום, 2–3 שיעורים | בודקים שכולם הצליחו להתקין |
| 4–7 | חזרה חכמה, משחקים, ליגה או קבוצה | **עדכון ראשון** לפי המשוב, עם הערות גרסה |
| 8–11 | שיחת AI, סיכום הטעויות, כפתור הדיווח | **עדכון שני** |
| 12–14 | שאלון קצר: מה הפריע, מה חסר, האם ימשיכו | מסכמים את המשוב ואת התיקונים |

עוקבים אחרי השימוש בפועל לפי אירועי האנליטיקה ([analytics.md](analytics.md)), ומזכירים למי שהפסיק.

**השאלון של Apply for production** – מכינים מראש תשובות עם עובדות מהטבלה: איך גויסו הבודקים, באילו יכולות השתמשו, איזה משוב התקבל ואיך נאסף, אילו עדכונים יצאו בעקבותיו, למי האפליקציה מיועדת, ולמה היא מוכנה. לא כותבים דבר שלא קרה.

### 7. למלא את טפסי App content
תשובות לפי מה שהאפליקציה עושה היום. אם מוסיפים פרסומות, תשלומים או SDK חדש, צריך לעדכן.

**Privacy policy:** `https://baktanaenglish.co.il/privacy.html` (אחרי המעבר לדומיין, [domain.md](domain.md). עד אז: `https://rikigrossman.github.io/baktana-english/privacy.html`)

**App access:** הלימוד זמין בלי התחברות, אבל שיחות ה־AI דורשות חשבון ופרימיום. לכן בוחרים "All or some functionality is restricted" ונותנים לבודקים של Google **חשבון בדיקה עם פרימיום**: יוצרים משתמש, מוסיפים את האימייל שלו לסוד `PREMIUM_EMAILS`, ורושמים בטופס אימייל, סיסמה ו־"Open the phone tab (שיחה) and pick a character".

**Ads:** No.

**Content rating (IARC):** קטגוריה Reference, News, or Educational. אין אלימות, מין, שפה גסה, הימורים או סמים. אינטראקציה בין משתמשים: אין צ'אט, אבל שם תצוגה, שם קבוצה וחיית המחמד (כולל השם שלה) מוצגים ללומדים אחרים, ולכן עונים שמשתמשים יכולים לראות תוכן של אחרים. שיחות הטלפון הן עם AI ולא עם אנשים. רכישות בתוך האפליקציה: כן (מנוי).

**Target audience:** ‏13–15, 16–17, 18+ (שלב 2).

**Data safety:**

| שאלה | תשובה |
|---|---|
| Does your app collect or share user data? | Yes (collects; does **not** share) |
| Is all data encrypted in transit? | Yes (HTTPS בלבד) |
| Do you provide a way for users to request deletion? | Yes. URL: `https://baktanaenglish.co.il/privacy.html#delete` |

| סוג מידע (Play) | אופציונלי? | מטרה | מה זה אצלנו |
|---|---|---|---|
| Personal info → **Email address** | כן (רק עם חשבון) | Account management, App functionality | |
| Personal info → **Name** | כן | Account management, App functionality | שם התצוגה, מוצג בליגה ובקבוצות |
| Personal info → **User IDs** | כן | Account management, App functionality | מזהה החשבון (נשלח גם ל־RevenueCat) |
| Financial info → **Purchase history** | כן | App functionality | מנוי הפרימיום: עד מתי בתוקף, אם מתחדש ואיזה מסלול. Google Play ו־RevenueCat מעבדים את הרכישה |
| Messages → **Other in-app messages** | כן | App functionality | הטקסט של שיחות ה־AI, שנשלח דרך השרת שלנו ל־**Anthropic**, גם לסיכום אחרי השיחה |
| Audio → **Voice or sound recordings** | כן (אפשר לכבות ולהקליד) | App functionality | זיהוי הדיבור של המכשיר (Google). אנחנו לא שומרים הקלטה. מסמנים "processed ephemerally" |
| App activity → **App interactions** | כן (אנליטיקה ניתנת לכיבוי) | Analytics, App functionality | אירועי שיעור, התקדמות לסנכרון, וזמן לימוד שנשלח ל"היום שלי" |
| App activity → **Other user-generated content** | כן | App functionality, Fraud prevention, security, and compliance | דיווחים על תשובות AI (כולל התשובה שדווחה), שמות קבוצות, ותיאור חיית המחמד שנשלח ל־Anthropic |
| **Device or other IDs** | כן | Analytics | מזהה התקנה אקראי (`anon_id`), לא מזהה מכשיר |

**למה "לא משותף":**
- Supabase, ‏Anthropic, ‏RevenueCat ו־Google הם **ספקי שירות** שמעבדים מידע עבורנו, ו־Play לא מחשיבה העברה כזאת כ־"sharing".
- החיבור ל"היום שלי" הוא **ביוזמת המשתמש** (הדבקת קוד), וההודעה נשלחת לתיבת הדואר שלו.
- אין פרסומות ואין העברה לצורכי שיווק.

**שיחות AI – לא לסמן "ephemeral":** אנחנו לא שומרים את תוכן השיחה, אבל Anthropic עשויה לשמור אותו לזמן מוגבל לפי התנאים שלה. לכן מצהירים "collected" בלי "ephemeral". לפני ההגשה כדאי לבדוק את תנאי שמירת הנתונים בחשבון ה־API שלכם.

**לאמת לפני ההגשה:** ההגדרות של "sharing" ו־"ephemeral" נלקחו מתקציר חיפוש של [דף העזרה של Google](https://support.google.com/googleplay/android-developer/answer/10787469), שלא נפתח מסביבת הפיתוח. כדאי לעבור עליו, ועל הנחיות Data safety של RevenueCat לגבי ה־SDK שלה.

### 8. דף החנות (Store listing)
- **אייקון:** 512×512 PNG. מרנדרים מהלוגו ב־`public/icons/` (ראו `tools/render-icons.mjs`).
- **Feature graphic:** 1024×500.
- **צילומי מסך:** לפחות 2 (מומלץ 4–8) מטלפון: מסלול הלימוד, תרגיל, סיום שיעור, ליגה.
- **טקסטים וגרפיקה:** מוכנים ב־[store-assets/listing.md](../store-assets/listing.md).
- **קטגוריה:** Education. **אימייל ליצירת קשר:** `r0583288673@gmail.com` (כמו בדפי המשפט).

### 9. לפני Production – לבדוק במכשיר אמיתי
- [ ] "המשך עם Google" חוזר לאפליקציה ומחבר (השתנה מנגנון החזרה).
- [ ] רכישת בדיקה, כולל יציאה לאפליקציה אחרת באמצע וחזרה.
- [ ] שיחת AI: תשובה, כפתור הדיווח (ושהשורה מופיעה ב־`ai_reports`), והטעויות בסיכום ובחזרה.
- [ ] "היום שלי": מדביקים קוד, מסיימים שיעור ובודקים שההודעה הגיעה.

**פתוח לפני מכירה לציבור:** סעיפי המנוי עדיין **לא** מפורסמים ב־`terms.html` וב־`privacy.html` (טיוטה ב־[legal-premium-draft.md](legal-premium-draft.md)). Data safety מצהיר על Purchase history, ולכן מדיניות הפרטיות חייבת לתאר אותו לפני ההגשה.

## בהמשך: App Store (אייפון)
- חשבון Apple Developer: ‏99$ לשנה.
- מוסיפים את `@capacitor/ios` ובונים במק או בשירות בנייה בענן.
- צריך לכתוב ב־Swift תוסף זיהוי דיבור שמקביל ל־`SpeechRecognizerPlugin.java`.
- מחיקת חשבון ומדיניות פרטיות כבר מוכנות, וגם App Store מחייב אותן.
- ב־App Store Connect ממלאים "App Privacy" עם אותם סוגי מידע כמו בטבלה למעלה.
