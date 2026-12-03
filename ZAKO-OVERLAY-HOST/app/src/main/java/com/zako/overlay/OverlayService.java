package com.zako.overlay;
import android.app.*;
import android.content.*;
import android.graphics.*;
import android.graphics.drawable.GradientDrawable;
import android.os.*;
import android.view.*;
import android.widget.*;
import java.util.Locale;
public class OverlayService extends Service {
 private WindowManager wm; private View bubble,panel; private WindowManager.LayoutParams bubbleLp; private SurfaceView surfaceView; private HandlerThread glThread; private Handler gl; private boolean panelOpen=false, attached=false; private long lastFrame=0;
 private int type(){return Build.VERSION.SDK_INT>=26?WindowManager.LayoutParams.TYPE_APPLICATION_OVERLAY:WindowManager.LayoutParams.TYPE_PHONE;}
 private int dp(float n){return (int)(n*getResources().getDisplayMetrics().density+.5f);}
 private GradientDrawable bg(int color,int stroke){GradientDrawable d=new GradientDrawable();d.setColor(color);d.setCornerRadius(dp(18));if(stroke!=0)d.setStroke(dp(1.5f),stroke);return d;}
 @Override public void onCreate(){super.onCreate();wm=(WindowManager)getSystemService(WINDOW_SERVICE);if(Build.VERSION.SDK_INT>=26){NotificationChannel ch=new NotificationChannel("zako_overlay","ZAKO Overlay",NotificationManager.IMPORTANCE_MIN);((NotificationManager)getSystemService(NOTIFICATION_SERVICE)).createNotificationChannel(ch);Notification n=new Notification.Builder(this,"zako_overlay").setContentTitle("ZAKO floating controller").setSmallIcon(android.R.drawable.ic_menu_view).build();startForeground(77,n);}showBubble();}
 private void showBubble(){if(bubble!=null)return;TextView z=new TextView(this);z.setText("Z");z.setTextColor(0xffb7ff35);z.setTextSize(27);z.setTypeface(Typeface.DEFAULT_BOLD);z.setGravity(Gravity.CENTER);z.setBackground(bg(0xff101827,0xff35d6ff));bubble=z;bubbleLp=new WindowManager.LayoutParams(dp(62),dp(62),type(),WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE|WindowManager.LayoutParams.FLAG_LAYOUT_IN_SCREEN,PixelFormat.TRANSLUCENT);bubbleLp.gravity=Gravity.TOP|Gravity.START;bubbleLp.x=dp(16);bubbleLp.y=dp(190);z.setOnTouchListener(new View.OnTouchListener(){float sx,sy;int ox,oy;boolean drag;public boolean onTouch(View v,MotionEvent e){switch(e.getAction()){case MotionEvent.ACTION_DOWN:sx=e.getRawX();sy=e.getRawY();ox=bubbleLp.x;oy=bubbleLp.y;drag=false;return true;case MotionEvent.ACTION_MOVE:int dx=(int)(e.getRawX()-sx),dy=(int)(e.getRawY()-sy);if(Math.abs(dx)+Math.abs(dy)>10)drag=true;bubbleLp.x=ox+dx;bubbleLp.y=oy+dy;try{wm.updateViewLayout(bubble,bubbleLp);}catch(Exception ignored){}return true;case MotionEvent.ACTION_UP:if(!drag)togglePanel();return true;}return true;}});wm.addView(bubble,bubbleLp);}
 private TextView label(String s,int size,int color){TextView t=new TextView(this);t.setText(s);t.setTextSize(size);t.setTextColor(color);t.setGravity(Gravity.CENTER_VERTICAL);return t;}
 private void togglePanel(){if(panelOpen)hidePanel();else showPanel();}
 private void showPanel(){if(panel!=null)return;LinearLayout card=new LinearLayout(this);card.setOrientation(1);card.setPadding(dp(14),dp(12),dp(14),dp(12));card.setBackground(bg(0xf0121926,0xff35d6ff));
  TextView title=label("ZAKO KURO ENGINE",19,Color.WHITE);title.setTypeface(Typeface.DEFAULT_BOLD);card.addView(title,new LinearLayout.LayoutParams(-1,dp(38)));
  TextView status=label("INITIALIZING NATIVE SURFACE…",11,0xffa9bdd3);card.addView(status,new LinearLayout.LayoutParams(-1,dp(26)));
  surfaceView=new SurfaceView(this);surfaceView.setZOrderMediaOverlay(true);surfaceView.getHolder().setFormat(PixelFormat.TRANSLUCENT);card.addView(surfaceView,new LinearLayout.LayoutParams(-1,dp(250)));
  TextView footer=label("DRAG Z TO MOVE  •  TAP TO TOGGLE",10,0xff7ddfff);card.addView(footer,new LinearLayout.LayoutParams(-1,dp(28)));
  TextView close=label("CLOSE",13,0xffb7ff35);close.setGravity(Gravity.CENTER);close.setBackground(bg(0xff26364a,0));card.addView(close,new LinearLayout.LayoutParams(-1,dp(38)));close.setOnClickListener(v->hidePanel());
  panel=card;WindowManager.LayoutParams p=new WindowManager.LayoutParams(dp(320),WindowManager.LayoutParams.WRAP_CONTENT,type(),WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE|WindowManager.LayoutParams.FLAG_LAYOUT_IN_SCREEN,PixelFormat.TRANSLUCENT);p.gravity=Gravity.CENTER;wm.addView(panel,p);
  glThread=new HandlerThread("ZAKO-GL");glThread.start();gl=new Handler(glThread.getLooper());
  surfaceView.getHolder().addCallback(new android.view.SurfaceHolder.Callback(){
   public void surfaceCreated(android.view.SurfaceHolder h){gl.post(()->{attached=NativeBridge.attach(h.getSurface());if(attached){lastFrame=System.nanoTime();frame();}else runOnUiStatus("ENGINE SURFACE ATTACH FAILED");});}
   public void surfaceChanged(android.view.SurfaceHolder h,int f,int w,int he){}
   public void surfaceDestroyed(android.view.SurfaceHolder h){if(gl!=null)gl.post(()->{if(attached){NativeBridge.detach();attached=false;}});}
  });
  surfaceView.setOnTouchListener((v,e)->{final float x=e.getX(),y=e.getY();final int a=e.getActionMasked(),id=e.getPointerId(e.getActionIndex());if(gl!=null)gl.post(()->{if(attached)NativeBridge.touch(x,y,a,id);});return true;});
  panelOpen=true;
 }
 private void frame(){if(gl==null||!attached)return;long now=System.nanoTime();float dt=(now-lastFrame)/1_000_000_000f;lastFrame=now;NativeBridge.render(dt);gl.postDelayed(this::frame,16);}
 private void runOnUiStatus(String s){new Handler(Looper.getMainLooper()).post(()->{if(panel!=null){LinearLayout l=(LinearLayout)panel;if(l.getChildCount()>1)((TextView)l.getChildAt(1)).setText(s);}});}
 private void hidePanel(){if(panel!=null){try{wm.removeView(panel);}catch(Exception ignored){}panel=null;}panelOpen=false;if(gl!=null){gl.post(()->{if(attached){NativeBridge.detach();attached=false;}});glThread.quitSafely();glThread=null;gl=null;}surfaceView=null;}
 @Override public int onStartCommand(Intent i,int f,int id){if(bubble==null)showBubble();return START_STICKY;}
 @Override public void onDestroy(){hidePanel();if(bubble!=null){try{wm.removeView(bubble);}catch(Exception ignored){}bubble=null;}super.onDestroy();}
 @Override public IBinder onBind(Intent i){return null;}
}