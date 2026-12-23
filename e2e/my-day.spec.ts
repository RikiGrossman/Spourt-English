import { expect, test } from '@playwright/test';
import { finishLesson, lesson, openLesson, recordSpeech, seedProgress, toPath } from './helpers';

/** The link to "היום שלי": Firestore is intercepted, so nothing leaves the machine. */
test('after a lesson, a message goes to the connected inbox', async ({ page }) => {
  const sent: { url: string; body: { fields: Record<string, { stringValue?: string }> } }[] = [];
  await page.route('https://firestore.googleapis.com/**', async (route) => {
    sent.push({ url: route.request().url(), body: route.request().postDataJSON() });
    await route.fulfill({ json: {} });
  });
  await recordSpeech(page);
  await seedProgress(page, {});
  await page.goto('/');
  await page.locator('.profile-chip').click();
  const card = page.locator('.my-day');
  await card.getByRole('textbox').fill('0123456789abcdef0123456789abcdef');
  await card.getByRole('button', { name: 'חיבור' }).click();
  await expect(card.getByRole('status')).toContainText('מחובר');

  await toPath(page);
  await openLesson(page, 'u1l1');
  await finishLesson(page, lesson('u1l1'));
  await expect.poll(() => sent.length).toBe(1);
  expect(sent[0].url).toContain('/documents/inbox/0123456789abcdef0123456789abcdef/items?documentId=e');
  expect(sent[0].body.fields.text.stringValue).toMatch(/^עשיתי אנגלית ב-Baktana · \d+ דקות ✓$/);
});
