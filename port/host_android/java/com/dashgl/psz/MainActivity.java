package com.dashgl.psz;

import android.app.Activity;
import android.content.Context;
import android.content.Intent;
import android.content.SharedPreferences;
import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.Rect;
import android.graphics.RectF;
import android.media.AudioAttributes;
import android.media.AudioFormat;
import android.media.AudioTrack;
import android.net.Uri;
import android.os.Bundle;
import android.os.Process;
import android.view.Gravity;
import android.view.InputDevice;
import android.view.KeyEvent;
import android.view.MotionEvent;
import android.view.SurfaceHolder;
import android.view.SurfaceView;
import android.view.View;
import android.view.WindowManager;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.TextView;

import java.io.File;
import java.io.FileOutputStream;
import java.io.InputStream;

public class MainActivity extends Activity {
    private static final int REQ_PICK_ROM = 1001;
    private static final int DS_W = 256;
    private static final int DS_WIDE_16_10_W = 308;
    private static final int DS_WIDE_W = 342;
    private static final int DS_WIDE_21_9_W = 448;
    private static final int DS_H = 192;
    private static final String[] ASPECT_LABELS = {"Fit to Device", "4:3", "16:10", "16:9", "21:9"};

    static {
        System.loadLibrary("psz");
    }

    private native int nativeInit(String romPath, String savePath);
    private native void nativeSetScale(int scale);
    private native void nativeSetBaseWidth(int baseW);
    private native void nativeSetWidescreen(int ws);
    private native int nativeGetSwapLcd();
    private native void nativeSetAnalog(int lx, int ly, int rx);
    private native int nativeStepFrame(int keyLo, int keyXy, int touchX, int touchY, int touchDown,
                                       Bitmap eng0Bmp, Bitmap eng1Bmp);
    private native int nativeCopyMidpoint(Bitmap eng0Bmp, Bitmap eng1Bmp);
    private native int nativeAudioMix(short[] outStereo, int numFrames);
    private native void nativeShutdown();

    private File romFile;
    private File saveFile;
    private TextView statusView;
    private Button pickBtn;
    private GameView gameView;

    // Active-high bitmasks from physical gamepad & virtual touch buttons
    private volatile int padLoMask = 0;   // bits 0..9: A,B,Sel,Start,Right,Left,Up,Down,R,L
    private volatile int padXyMask = 0;   // bits 10..11: X,Y
    private volatile int vpadLoMask = 0;
    private volatile int vpadXyMask = 0;
    private volatile int analogLx = 0;
    private volatile int analogLy = 0;
    private volatile int analogRx = 0;
    private volatile int touchX = 0;
    private volatile int touchY = 0;
    private volatile int touchDown = 0;
    private volatile boolean showOverlay = true;
    private volatile boolean singleScreen = true; // Default Single-Screen on Android (toggleable for AYN Thor / Pocket Duo)
    private volatile int aspectMode = 0;          // 0=Fit to Device, 1=4:3, 2=16:10, 3=16:9, 4=21:9
    private volatile boolean singleSwapped = false;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        hideSystemUi();

        SharedPreferences prefs = getSharedPreferences("psz_prefs", MODE_PRIVATE);
        singleScreen = prefs.getBoolean("single_screen", true);
        aspectMode = prefs.getInt("aspect_mode", 0);

        romFile = new File(getFilesDir(), "psz-us.nds");
        saveFile = new File(getFilesDir(), "psz_save.sav");

        if (romFile.isFile() && romFile.length() >= 0x100000) {
            startGame();
        } else {
            showSetupUi("Select your legally obtained Phantasy Star 0 (USA).nds ROM (game code C24E).\n"
                    + "It will be verified and stored inside the app so future launches boot straight in.");
        }
    }

    private void hideSystemUi() {
        View decor = getWindow().getDecorView();
        decor.setSystemUiVisibility(
                View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY
                        | View.SYSTEM_UI_FLAG_FULLSCREEN
                        | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                        | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                        | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                        | View.SYSTEM_UI_FLAG_LAYOUT_STABLE);
    }

    @Override
    public void onWindowFocusChanged(boolean hasFocus) {
        super.onWindowFocusChanged(hasFocus);
        if (hasFocus) hideSystemUi();
    }

    private void showSetupUi(String msg) {
        LinearLayout root = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL);
        root.setGravity(Gravity.CENTER);
        root.setBackgroundColor(Color.rgb(11, 15, 24));
        int pad = (int) (24 * getResources().getDisplayMetrics().density);
        root.setPadding(pad, pad, pad, pad);

        TextView title = new TextView(this);
        title.setText("Phantasy Star Zero");
        title.setTextColor(Color.WHITE);
        title.setTextSize(26f);
        title.setGravity(Gravity.CENTER);
        root.addView(title);

        statusView = new TextView(this);
        statusView.setText(msg);
        statusView.setTextColor(Color.rgb(180, 200, 225));
        statusView.setTextSize(15f);
        statusView.setGravity(Gravity.CENTER);
        statusView.setPadding(0, pad / 2, 0, pad);
        root.addView(statusView);

        Button modeBtn = new Button(this);
        modeBtn.setText(singleScreen ? "Screen Mode: Single-Screen (Default)"
                                     : "Screen Mode: Dual-Screen (Thor / Duo)");
        modeBtn.setOnClickListener(v -> {
            singleScreen = !singleScreen;
            getSharedPreferences("psz_prefs", MODE_PRIVATE).edit().putBoolean("single_screen", singleScreen).apply();
            modeBtn.setText(singleScreen ? "Screen Mode: Single-Screen (Default)"
                                         : "Screen Mode: Dual-Screen (Thor / Duo)");
        });
        root.addView(modeBtn);

        Button aspectSetupBtn = new Button(this);
        aspectSetupBtn.setText("Aspect Ratio: " + ASPECT_LABELS[aspectMode % ASPECT_LABELS.length]);
        aspectSetupBtn.setOnClickListener(v -> {
            aspectMode = (aspectMode + 1) % ASPECT_LABELS.length;
            getSharedPreferences("psz_prefs", MODE_PRIVATE).edit().putInt("aspect_mode", aspectMode).apply();
            aspectSetupBtn.setText("Aspect Ratio: " + ASPECT_LABELS[aspectMode]);
        });
        root.addView(aspectSetupBtn);

        pickBtn = new Button(this);
        pickBtn.setText("Choose Phantasy Star 0 (USA).nds");
        pickBtn.setOnClickListener(v -> launchRomPicker());
        root.addView(pickBtn);

        setContentView(root);
    }

    private void launchRomPicker() {
        Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT);
        intent.addCategory(Intent.CATEGORY_OPENABLE);
        intent.setType("*/*");
        startActivityForResult(intent, REQ_PICK_ROM);
    }

    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        if (requestCode != REQ_PICK_ROM || resultCode != RESULT_OK || data == null) return;
        Uri uri = data.getData();
        if (uri == null) return;

        if (pickBtn != null) pickBtn.setEnabled(false);
        if (statusView != null) statusView.setText("Verifying & copying ROM...");

        new Thread(() -> {
            File tmp = new File(getFilesDir(), "psz-us.nds.tmp");
            try (InputStream in = getContentResolver().openInputStream(uri)) {
                if (in == null) throw new Exception("Could not open selected file.");
                byte[] hdr = new byte[0x170];
                int got = 0;
                while (got < hdr.length) {
                    int n = in.read(hdr, got, hdr.length - got);
                    if (n < 0) break;
                    got += n;
                }
                if (got < 0x170) throw new Exception("File is too small to be a Nintendo DS ROM.");
                String code = new String(hdr, 0x0c, 4, "US-ASCII");
                if (!"C24E".equals(code)) {
                    if ("C24P".equals(code)) {
                        throw new Exception("Detected European ROM (C24P). This port requires the USA release (C24E).");
                    } else if ("C24J".equals(code)) {
                        throw new Exception("Detected Japanese ROM (C24J). This port requires the USA release (C24E).");
                    }
                    throw new Exception("Unsupported ROM (game code '" + code + "'). Requires Phantasy Star 0 (USA) [C24E].");
                }
                try (FileOutputStream out = new FileOutputStream(tmp)) {
                    out.write(hdr, 0, got);
                    byte[] buf = new byte[256 * 1024];
                    long total = got;
                    int n;
                    while ((n = in.read(buf)) > 0) {
                        out.write(buf, 0, n);
                        total += n;
                    }
                    if (total < 0x100000) throw new Exception("ROM file is truncated (" + total + " bytes).");
                }
                if (romFile.exists()) romFile.delete();
                if (!tmp.renameTo(romFile)) throw new Exception("Failed to finalize ROM copy.");
                runOnUiThread(this::startGame);
            } catch (Exception e) {
                if (tmp.exists()) tmp.delete();
                String err = e.getMessage() != null ? e.getMessage() : e.toString();
                runOnUiThread(() -> {
                    if (statusView != null) statusView.setText("Error: " + err);
                    if (pickBtn != null) pickBtn.setEnabled(true);
                });
            }
        }).start();
    }

    private void startGame() {
        gameView = new GameView(this);
        setContentView(gameView);
    }

    @Override
    protected void onPause() {
        super.onPause();
        if (gameView != null) gameView.setAudioPaused(true);
    }

    @Override
    protected void onResume() {
        super.onResume();
        if (gameView != null) gameView.setAudioPaused(false);
    }

    @Override
    protected void onDestroy() {
        if (gameView != null) gameView.stopLoop();
        nativeShutdown();
        super.onDestroy();
    }

    // Physical Gamepad / Keyboard mapping
    private boolean handleKey(int keyCode, boolean down) {
        int lo = 0, xy = 0;
        switch (keyCode) {
            case KeyEvent.KEYCODE_BUTTON_B:
            case KeyEvent.KEYCODE_Z:            lo = 1 << 0; break; // DS A (East)
            case KeyEvent.KEYCODE_BUTTON_A:
            case KeyEvent.KEYCODE_X:            lo = 1 << 1; break; // DS B (South)
            case KeyEvent.KEYCODE_BUTTON_SELECT:
            case KeyEvent.KEYCODE_SHIFT_RIGHT:  lo = 1 << 2; break; // Select
            case KeyEvent.KEYCODE_BUTTON_START:
            case KeyEvent.KEYCODE_ENTER:        lo = 1 << 3; break; // Start
            case KeyEvent.KEYCODE_DPAD_RIGHT:   lo = 1 << 4; break;
            case KeyEvent.KEYCODE_DPAD_LEFT:    lo = 1 << 5; break;
            case KeyEvent.KEYCODE_DPAD_UP:      lo = 1 << 6; break;
            case KeyEvent.KEYCODE_DPAD_DOWN:    lo = 1 << 7; break;
            case KeyEvent.KEYCODE_BUTTON_R1:
            case KeyEvent.KEYCODE_W:            lo = 1 << 8; break; // R
            case KeyEvent.KEYCODE_BUTTON_L1:
            case KeyEvent.KEYCODE_Q:            lo = 1 << 9; break; // L
            case KeyEvent.KEYCODE_BUTTON_Y:
            case KeyEvent.KEYCODE_S:            xy = 1 << 10; break; // DS X (North)
            case KeyEvent.KEYCODE_BUTTON_X:
            case KeyEvent.KEYCODE_A:            xy = 1 << 11; break; // DS Y (West)
            default: return false;
        }
        if (down) {
            showOverlay = false;
            padLoMask |= lo;
            padXyMask |= xy;
        } else {
            padLoMask &= ~lo;
            padXyMask &= ~xy;
        }
        return true;
    }

    @Override
    public boolean dispatchKeyEvent(KeyEvent event) {
        int act = event.getAction();
        if (act == KeyEvent.ACTION_DOWN || act == KeyEvent.ACTION_UP) {
            if (handleKey(event.getKeyCode(), act == KeyEvent.ACTION_DOWN)) return true;
        }
        return super.dispatchKeyEvent(event);
    }

    @Override
    public boolean dispatchGenericMotionEvent(MotionEvent event) {
        if ((event.getSource() & InputDevice.SOURCE_JOYSTICK) != 0
                && event.getAction() == MotionEvent.ACTION_MOVE) {
            showOverlay = false;
            float lx = event.getAxisValue(MotionEvent.AXIS_X);
            float ly = event.getAxisValue(MotionEvent.AXIS_Y);
            float rx = event.getAxisValue(MotionEvent.AXIS_Z);
            if (Math.abs(rx) < 0.05f) rx = event.getAxisValue(MotionEvent.AXIS_RX);
            float hx = event.getAxisValue(MotionEvent.AXIS_HAT_X);
            float hy = event.getAxisValue(MotionEvent.AXIS_HAT_Y);
            int ilx = Math.max(-127, Math.min(127, Math.round(lx * 127.0f)));
            int ily = Math.max(-127, Math.min(127, Math.round(ly * 127.0f)));
            int irx = Math.max(-127, Math.min(127, Math.round(rx * 127.0f)));
            boolean hatActive = (Math.abs(hx) > 0.5f || Math.abs(hy) > 0.5f);
            analogLx = (!hatActive && (ilx * ilx + ily * ily) >= 24 * 24) ? ilx : 0;
            analogLy = (!hatActive && (ilx * ilx + ily * ily) >= 24 * 24) ? ily : 0;
            analogRx = (Math.abs(irx) >= 18) ? irx : 0;
            int dpad = 0;
            if (lx > 0.35f || hx > 0.5f)  dpad |= (1 << 4);
            if (lx < -0.35f || hx < -0.5f) dpad |= (1 << 5);
            if (ly < -0.35f || hy < -0.5f) dpad |= (1 << 6);
            if (ly > 0.35f || hy > 0.5f)  dpad |= (1 << 7);
            if (dpad == 0 && (ilx * ilx + ily * ily) >= 24 * 24) dpad = (1 << 6);
            padLoMask = (padLoMask & ~0x00f0) | dpad;
            return true;
        }
        return super.dispatchGenericMotionEvent(event);
    }

    private class GameView extends SurfaceView implements SurfaceHolder.Callback, Runnable {
        private Thread renderThread;
        private Thread audioThread;
        private volatile boolean running = false;
        private volatile boolean audioPaused = false;
        private AudioTrack audioTrack;
        private volatile int resScale = 2; // Default 2x HD; tap pill to cycle 1x..4x
        private volatile int pendingScale = 2;
        private volatile int activeBaseW = DS_WIDE_W;
        private volatile int surfaceW = 960;
        private volatile int surfaceH = 544;
        private Bitmap eng0Bmp = Bitmap.createBitmap(DS_WIDE_W * 2, DS_H * 2, Bitmap.Config.ARGB_8888);
        private final Bitmap eng1Bmp = Bitmap.createBitmap(DS_W, DS_H, Bitmap.Config.ARGB_8888);
        private final Paint bmpPaint = new Paint(Paint.FILTER_BITMAP_FLAG);
        private final Paint uiFill = new Paint(Paint.ANTI_ALIAS_FLAG);
        private final Paint uiStroke = new Paint(Paint.ANTI_ALIAS_FLAG);
        private final Paint uiText = new Paint(Paint.ANTI_ALIAS_FLAG);

        private final Rect topRect = new Rect();
        private final Rect botRect = new Rect();
        private final RectF toggleBtn = new RectF();
        private final RectF resBtn = new RectF();
        private final RectF modeBtn = new RectF();
        private final RectF swapBtn = new RectF();
        private final RectF[] vBtns = new RectF[12]; // 0:A 1:B 2:Sel 3:Start 4:R 5:L 6:U 7:D 8:RB 9:LB 10:X 11:Y
        private final String[] vLabels = {"A","B","SEL","STA","▶","◀","▲","▼","R","L","X","Y"};

        GameView(Context ctx) {
            super(ctx);
            getHolder().addCallback(this);
            bmpPaint.setFilterBitmap(true);
            uiFill.setColor(Color.argb(95, 30, 41, 59));
            uiStroke.setStyle(Paint.Style.STROKE);
            uiStroke.setStrokeWidth(3f);
            uiStroke.setColor(Color.argb(170, 56, 189, 248));
            uiText.setColor(Color.argb(220, 226, 232, 240));
            uiText.setTextAlign(Paint.Align.CENTER);
            for (int i = 0; i < vBtns.length; i++) vBtns[i] = new RectF();
        }

        private int computeBaseW(int w, int h) {
            if (!singleScreen) return DS_W;
            switch (aspectMode) {
                case 1: return DS_W;
                case 2: return DS_WIDE_16_10_W;
                case 3: return DS_WIDE_W;
                case 4: return DS_WIDE_21_9_W;
                default: {
                    if (w > 0 && h > 0) {
                        int bw = Math.round(DS_H * (float) w / (float) h) & ~1;
                        return Math.max(DS_W, Math.min(DS_WIDE_21_9_W, bw));
                    }
                    return DS_WIDE_W;
                }
            }
        }

        private void layoutRects(int w, int h) {
            surfaceW = w;
            surfaceH = h;
            boolean landscape = w > h;
            int bw = computeBaseW(w, h);
            if (singleScreen) {
                /* Single-Screen Mode: ONE full screen — zero Picture-in-Picture! */
                int sw = w;
                int sh = (int) (sw * (DS_H / (float) bw));
                if (sh > h) { sh = h; sw = (int) (sh * (bw / (float) DS_H)); }
                int x0 = (w - sw) / 2;
                int y0 = (h - sh) / 2;
                topRect.set(x0, y0, x0 + sw, y0 + sh);

                int subW = w;
                int subH = (int) (subW * (DS_H / (float) DS_W));
                if (subH > h) { subH = h; subW = (int) (subH * (DS_W / (float) DS_H)); }
                int sx0 = (w - subW) / 2;
                int sy0 = (h - subH) / 2;
                botRect.set(sx0, sy0, sx0 + subW, sy0 + subH);
            } else if (landscape) {
                int sw = w / 2;
                int sh = (int) (sw * (DS_H / (float) DS_W));
                if (sh > h) { sh = h; sw = (int) (sh * (DS_W / (float) DS_H)); }
                int y0 = (h - sh) / 2;
                int x0 = (w - sw * 2) / 2;
                topRect.set(x0, y0, x0 + sw, y0 + sh);
                botRect.set(x0 + sw, y0, x0 + sw * 2, y0 + sh);
            } else {
                int sh = (int) (h * 0.42f);
                int sw = (int) (sh * (DS_W / (float) DS_H));
                if (sw > w) { sw = w; sh = (int) (sw * (DS_H / (float) DS_W)); }
                int x0 = (w - sw) / 2;
                int y0 = (int) (h * 0.04f);
                topRect.set(x0, y0, x0 + sw, y0 + sh);
                botRect.set(x0, y0 + sh + 4, x0 + sw, y0 + sh * 2 + 4);
            }

            float u = Math.min(w, h) * 0.11f;
            float m = u * 0.35f;
            toggleBtn.set(w - u * 1.15f, m * 0.5f, w - m * 0.4f, m * 0.5f + u * 0.55f);
            resBtn.set(w - u * 1.15f, m * 0.5f + u * 0.68f, w - m * 0.4f, m * 0.5f + u * 1.23f);
            modeBtn.set(w - u * 1.15f, m * 0.5f + u * 1.36f, w - m * 0.4f, m * 0.5f + u * 1.91f);
            swapBtn.set(w - u * 1.15f, m * 0.5f + u * 2.04f, w - m * 0.4f, m * 0.5f + u * 2.59f);

            // Virtual D-pad bottom-left
            float cxL = m + u * 1.4f;
            float cyL = h - m - u * 1.4f;
            vBtns[6].set(cxL - u * 0.45f, cyL - u * 1.35f, cxL + u * 0.45f, cyL - u * 0.45f); // Up
            vBtns[7].set(cxL - u * 0.45f, cyL + u * 0.45f, cxL + u * 0.45f, cyL + u * 1.35f); // Down
            vBtns[5].set(cxL - u * 1.35f, cyL - u * 0.45f, cxL - u * 0.45f, cyL + u * 0.45f); // Left
            vBtns[4].set(cxL + u * 0.45f, cyL - u * 0.45f, cxL + u * 1.35f, cyL + u * 0.45f); // Right

            // Virtual ABXY bottom-right
            float cxR = w - m - u * 1.4f;
            float cyR = h - m - u * 1.4f;
            vBtns[10].set(cxR - u * 0.45f, cyR - u * 1.35f, cxR + u * 0.45f, cyR - u * 0.45f); // X
            vBtns[1].set(cxR - u * 0.45f, cyR + u * 0.45f, cxR + u * 0.45f, cyR + u * 1.35f);  // B
            vBtns[11].set(cxR - u * 1.35f, cyR - u * 0.45f, cxR - u * 0.45f, cyR + u * 0.45f); // Y
            vBtns[0].set(cxR + u * 0.45f, cyR - u * 0.45f, cxR + u * 1.35f, cyR + u * 0.45f);  // A

            // L / R shoulders
            vBtns[9].set(m, m * 0.5f, m + u * 1.1f, m * 0.5f + u * 0.6f);
            vBtns[8].set(w - m - u * 2.4f, m * 0.5f, w - m - u * 1.3f, m * 0.5f + u * 0.6f);

            // Select / Start bottom-center
            float midX = w * 0.5f;
            vBtns[2].set(midX - u * 1.1f, h - m - u * 0.55f, midX - u * 0.1f, h - m);
            vBtns[3].set(midX + u * 0.1f, h - m - u * 0.55f, midX + u * 1.1f, h - m);
            uiText.setTextSize(u * 0.36f);
        }

        @Override
        public boolean onTouchEvent(MotionEvent e) {
            int act = e.getActionMasked();
            int upIdx = (act == MotionEvent.ACTION_POINTER_UP || act == MotionEvent.ACTION_UP)
                    ? e.getActionIndex() : -1;

            if (act == MotionEvent.ACTION_DOWN && toggleBtn.contains(e.getX(), e.getY())) {
                showOverlay = !showOverlay;
                return true;
            }
            if (act == MotionEvent.ACTION_DOWN && resBtn.contains(e.getX(), e.getY())) {
                pendingScale = (pendingScale % 4) + 1;
                return true;
            }
            if (act == MotionEvent.ACTION_DOWN && modeBtn.contains(e.getX(), e.getY())) {
                if (singleScreen) {
                    if (aspectMode + 1 < ASPECT_LABELS.length) {
                        aspectMode++;
                    } else {
                        singleScreen = false;
                        aspectMode = 0;
                    }
                } else {
                    singleScreen = true;
                    aspectMode = 0;
                }
                getSharedPreferences("psz_prefs", MODE_PRIVATE).edit()
                        .putBoolean("single_screen", singleScreen)
                        .putInt("aspect_mode", aspectMode).apply();
                return true;
            }
            if (act == MotionEvent.ACTION_DOWN && singleScreen && swapBtn.contains(e.getX(), e.getY())) {
                singleSwapped = !singleSwapped;
                return true;
            }

            int lo = 0, xy = 0;
            int tx = 0, ty = 0, td = 0;
            if (act != MotionEvent.ACTION_CANCEL) {
                int count = e.getPointerCount();
                for (int p = 0; p < count; p++) {
                    if (p == upIdx) continue;
                    float x = e.getX(p), y = e.getY(p);
                    boolean hitBtn = false;
                    if (showOverlay) {
                        for (int b = 0; b < vBtns.length; b++) {
                            if (vBtns[b].contains(x, y)) {
                                if (b < 10) lo |= (1 << b);
                                else xy |= (1 << b);
                                hitBtn = true;
                                break;
                            }
                        }
                    }
                    if (!hitBtn && botRect.contains((int) x, (int) y)) {
                        tx = (int) (((x - botRect.left) * DS_W) / Math.max(1, botRect.width()));
                        ty = (int) (((y - botRect.top) * DS_H) / Math.max(1, botRect.height()));
                        td = 1;
                    }
                }
            }
            vpadLoMask = lo;
            vpadXyMask = xy;
            touchX = tx;
            touchY = ty;
            touchDown = td;
            return true;
        }

        @Override
        public void surfaceCreated(SurfaceHolder holder) {
            running = true;
            renderThread = new Thread(this, "PSZ-Render");
            renderThread.start();
        }

        @Override
        public void surfaceChanged(SurfaceHolder holder, int format, int width, int height) {
            layoutRects(width, height);
        }

        @Override
        public void surfaceDestroyed(SurfaceHolder holder) {
            stopLoop();
        }

        void setAudioPaused(boolean paused) {
            audioPaused = paused;
            AudioTrack at = audioTrack;
            if (at != null) {
                try {
                    if (paused) at.pause();
                    else if (running) at.play();
                } catch (IllegalStateException ignored) {}
            }
        }

        private void startAudioThread() {
            if (audioThread != null) return;
            audioThread = new Thread(() -> {
                Process.setThreadPriority(Process.THREAD_PRIORITY_AUDIO);
                final int rate = 44100;
                final int chunkFrames = 512;
                int minBytes = AudioTrack.getMinBufferSize(
                        rate, AudioFormat.CHANNEL_OUT_STEREO, AudioFormat.ENCODING_PCM_16BIT);
                int bufBytes = Math.max(minBytes, chunkFrames * 4 * 4);
                AudioTrack at = null;
                try {
                    AudioAttributes attrs = new AudioAttributes.Builder()
                            .setUsage(AudioAttributes.USAGE_GAME)
                            .setContentType(AudioAttributes.CONTENT_TYPE_SONIFICATION)
                            .build();
                    AudioFormat fmt = new AudioFormat.Builder()
                            .setSampleRate(rate)
                            .setEncoding(AudioFormat.ENCODING_PCM_16BIT)
                            .setChannelMask(AudioFormat.CHANNEL_OUT_STEREO)
                            .build();
                    at = new AudioTrack(attrs, fmt, bufBytes, AudioTrack.MODE_STREAM, 0);
                    audioTrack = at;
                    if (!audioPaused) at.play();
                    short[] pcm = new short[chunkFrames * 2];
                    while (running) {
                        if (audioPaused) {
                            try { Thread.sleep(15); } catch (InterruptedException ignored) {}
                            continue;
                        }
                        int got = nativeAudioMix(pcm, chunkFrames);
                        if (got > 0) {
                            at.write(pcm, 0, got * 2);
                        }
                    }
                } catch (Throwable ignored) {
                } finally {
                    audioTrack = null;
                    if (at != null) {
                        try { at.pause(); at.flush(); at.release(); } catch (Throwable ignored) {}
                    }
                }
            }, "PSZ-Audio");
            audioThread.setDaemon(true);
            audioThread.start();
        }

        private void drawFrame() {
            Canvas c = getHolder().lockCanvas();
            if (c != null) {
                try {
                    layoutRects(c.getWidth(), c.getHeight());
                    c.drawColor(Color.rgb(11, 15, 24));
                    boolean swap = nativeGetSwapLcd() != 0;
                    if (singleScreen) {
                        if (singleSwapped) {
                            c.drawBitmap(swap ? eng1Bmp : eng0Bmp, null, botRect, bmpPaint);
                        } else {
                            c.drawBitmap(eng0Bmp, null, topRect, bmpPaint);
                        }
                    } else {
                        c.drawBitmap(swap ? eng0Bmp : eng1Bmp, null, topRect, bmpPaint);
                        c.drawBitmap(swap ? eng1Bmp : eng0Bmp, null, botRect, bmpPaint);
                    }

                    c.drawRoundRect(resBtn, 10f, 10f, uiFill);
                    c.drawRoundRect(resBtn, 10f, 10f, uiStroke);
                    c.drawText(resScale + "x", resBtn.centerX(), resBtn.centerY() + uiText.getTextSize() * 0.35f, uiText);

                    c.drawRoundRect(modeBtn, 10f, 10f, uiFill);
                    c.drawRoundRect(modeBtn, 10f, 10f, uiStroke);
                    String modeLbl = singleScreen ? (aspectMode == 0 ? "FIT" : ASPECT_LABELS[aspectMode]) : "DUAL";
                    c.drawText(modeLbl, modeBtn.centerX(), modeBtn.centerY() + uiText.getTextSize() * 0.35f, uiText);

                    if (singleScreen) {
                        c.drawRoundRect(swapBtn, 10f, 10f, uiFill);
                        c.drawRoundRect(swapBtn, 10f, 10f, uiStroke);
                        c.drawText("SWAP", swapBtn.centerX(), swapBtn.centerY() + uiText.getTextSize() * 0.35f, uiText);
                    }

                    c.drawRoundRect(toggleBtn, 10f, 10f, uiFill);
                    c.drawRoundRect(toggleBtn, 10f, 10f, uiStroke);
                    c.drawText("PAD", toggleBtn.centerX(), toggleBtn.centerY() + uiText.getTextSize() * 0.35f, uiText);

                    if (showOverlay) {
                        for (int i = 0; i < vBtns.length; i++) {
                            RectF r = vBtns[i];
                            c.drawRoundRect(r, 14f, 14f, uiFill);
                            c.drawRoundRect(r, 14f, 14f, uiStroke);
                            c.drawText(vLabels[i], r.centerX(), r.centerY() + uiText.getTextSize() * 0.35f, uiText);
                        }
                    }
                } finally {
                    getHolder().unlockCanvasAndPost(c);
                }
            }
        }

        private long paceVBlank(long nextNs, long vblankNs) {
            nextNs += vblankNs;
            long sleepNs = nextNs - System.nanoTime();
            if (sleepNs > 1000000L) {
                try { Thread.sleep(sleepNs / 1000000L, (int) (sleepNs % 1000000L)); }
                catch (InterruptedException ignored) {}
            } else if (sleepNs < -vblankNs * 4) {
                nextNs = System.nanoTime();
            }
            return nextNs;
        }

        void stopLoop() {
            running = false;
            if (audioThread != null) {
                try { audioThread.join(1000); } catch (InterruptedException ignored) {}
                audioThread = null;
            }
            if (renderThread != null) {
                try { renderThread.join(1000); } catch (InterruptedException ignored) {}
                renderThread = null;
            }
        }

        @Override
        public void run() {
            int rc = nativeInit(romFile.getAbsolutePath(), saveFile.getAbsolutePath());
            if (rc != 0) {
                runOnUiThread(() -> showSetupUi("Failed to boot ROM (error " + rc + "). Please choose Phantasy Star 0 (USA).nds again."));
                return;
            }
            activeBaseW = computeBaseW(surfaceW, surfaceH);
            if (eng0Bmp.getWidth() != activeBaseW * resScale || eng0Bmp.getHeight() != DS_H * resScale) {
                Bitmap old = eng0Bmp;
                eng0Bmp = Bitmap.createBitmap(activeBaseW * resScale, DS_H * resScale, Bitmap.Config.ARGB_8888);
                old.recycle();
            }
            nativeSetBaseWidth(activeBaseW);
            startAudioThread();
            final long vblankNs = 16666667L;
            long nextNs = System.nanoTime();
            while (running) {
                int wantScale = pendingScale;
                int wantBaseW = computeBaseW(surfaceW, surfaceH);
                if (wantScale != resScale || wantBaseW != activeBaseW) {
                    resScale = wantScale;
                    activeBaseW = wantBaseW;
                    Bitmap old = eng0Bmp;
                    eng0Bmp = Bitmap.createBitmap(activeBaseW * resScale, DS_H * resScale, Bitmap.Config.ARGB_8888);
                    old.recycle();
                    nativeSetBaseWidth(activeBaseW);
                    nativeSetScale(resScale);
                }
                int klo = 0x03ff & ~(padLoMask | vpadLoMask);
                int kxy = 0x2c00 & ~(padXyMask | vpadXyMask);
                nativeSetAnalog(analogLx, analogLy, analogRx);
                int vblanks = nativeStepFrame(klo, kxy, touchX, touchY, touchDown, eng0Bmp, eng1Bmp);
                if (vblanks == 0) break;

                drawFrame();
                nextNs = paceVBlank(nextNs, vblankNs);

                if (vblanks >= 2 && running) {
                    if (nativeCopyMidpoint(eng0Bmp, eng1Bmp) != 0) {
                        drawFrame();
                    }
                    nextNs = paceVBlank(nextNs, vblankNs);
                    for (int extra = 2; extra < vblanks && running; extra++) {
                        nextNs = paceVBlank(nextNs, vblankNs);
                    }
                }
            }
        }
    }
}
