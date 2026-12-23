package com.baktana.english;

import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;

/**
 * Receives the Google sign-in return link and passes it to MainActivity. MainActivity is singleTop (so a
 * purchase isn't cancelled), which alone would open a second copy of the app above the browser tab; these
 * flags instead return to the running one, which gets the link in onNewIntent (Capacitor's appUrlOpen).
 */
public class AuthRedirectActivity extends Activity {
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        Intent forward = new Intent(this, MainActivity.class);
        forward.setAction(Intent.ACTION_VIEW);
        forward.setData(getIntent().getData());
        forward.addFlags(Intent.FLAG_ACTIVITY_CLEAR_TOP | Intent.FLAG_ACTIVITY_SINGLE_TOP);
        startActivity(forward);
        finish();
    }
}
