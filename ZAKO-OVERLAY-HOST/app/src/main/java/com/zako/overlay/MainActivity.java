package com.zako.overlay;
import android.app.Activity;
import android.content.*;
import android.net.Uri;
import android.os.*;
import android.provider.Settings;
import android.graphics.Color;
import android.view.Gravity;
import android.widget.*;
public class MainActivity extends Activity {
 private static final int REQ=701;
 @Override public void onCreate(Bundle b){super.onCreate(b);
  LinearLayout root=new LinearLayout(this);root.setOrientation(1);root.setPadding(28,36,28,28);root.setGravity(Gravity.CENTER);root.setBackgroundColor(0xff0c111b);
  TextView title=new TextView(this);title.setText("ZAKO KURO ENGINE");title.setTextColor(Color.WHITE);title.setTextSize(25);title.setGravity(Gravity.CENTER);root.addView(title,new LinearLayout.LayoutParams(-1,76));
  TextView info=new TextView(this);info.setText("Floating controller • ImGui surface host • ARM64");info.setTextColor(0xffaebbd0);info.setTextSize(14);info.setGravity(Gravity.CENTER);root.addView(info,new LinearLayout.LayoutParams(-1,64));
  Button start=new Button(this);start.setText("START FLOATING ZAKO");root.addView(start,new LinearLayout.LayoutParams(-1,58));start.setOnClickListener(v->startOverlay());
  Button stop=new Button(this);stop.setText("STOP OVERLAY");root.addView(stop,new LinearLayout.LayoutParams(-1,54));stop.setOnClickListener(v->stopService(new Intent(this,OverlayService.class)));
  TextView note=new TextView(this);note.setText("Grant overlay permission when Android asks. Then return to your app and tap the Z bubble.");note.setTextColor(0xff91a1b7);note.setGravity(Gravity.CENTER);note.setTextSize(13);root.addView(note,new LinearLayout.LayoutParams(-1,100));setContentView(root);
 }
 private void startOverlay(){
  if(Build.VERSION.SDK_INT>=23&&!Settings.canDrawOverlays(this)){startActivityForResult(new Intent(Settings.ACTION_MANAGE_OVERLAY_PERMISSION, Uri.parse("package:"+getPackageName())),REQ);return;}
  Intent i=new Intent(this,OverlayService.class);if(Build.VERSION.SDK_INT>=26)startForegroundService(i);else startService(i);moveTaskToBack(true);
 }
 @Override protected void onActivityResult(int r,int c,Intent d){super.onActivityResult(r,c,d);if(r==REQ&& (Build.VERSION.SDK_INT<23||Settings.canDrawOverlays(this)))startOverlay();}
}