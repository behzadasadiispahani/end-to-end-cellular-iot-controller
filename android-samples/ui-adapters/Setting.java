package com.isfbehzad.hooshyar.process;

import android.content.Context;
import android.widget.Toast;

import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.nio.charset.Charset;

/**
 * Created by Behzad on 20/01/2018.
 */
public class Setting {

    public String PhoneNo;
    public Setting() {
        this.PhoneNo="";
    }

    private static boolean WRITE_LOCK_FLAG=false;

    ///////////////////
    public static boolean saveSetting(Setting setting) {
        if (References.context == null) return false;

        while (WRITE_LOCK_FLAG) {
            try {
                Thread.sleep(100);
            } catch (InterruptedException e) {
                //e.printStackTrace();
            }
        }
        WRITE_LOCK_FLAG = true;

        StringBuilder message = new StringBuilder();
        message.append(String.format("%s\n", setting.PhoneNo));
        try {
            Context context = References.context.getApplicationContext();
            File f = new File(context.getFilesDir(), "conf");
            if (f.exists()) {
                f.delete();
            }
            FileOutputStream fos = context.openFileOutput("conf", Context.MODE_PRIVATE);
            fos.write(message.toString().getBytes(Charset.defaultCharset()));
            //fos.flush();
            fos.close();
            WRITE_LOCK_FLAG = false;
            return true;

        } catch (Exception e) {
            Toast.makeText(References.context, "exc save:" + e.toString(), Toast.LENGTH_LONG).show();
            WRITE_LOCK_FLAG = false;
            return false;
        }
    }

    public static Setting loadSetting() {
        if (References.context == null) return null;

        byte[] byteBuffer = null;
        try {
            Context context = References.context.getApplicationContext();
            File f = new File(context.getFilesDir(), "conf");
            if (!f.exists()) {
                return null;
            }
            FileInputStream fis = context.openFileInput("conf");
            byteBuffer = new byte[1024];
            fis.read(byteBuffer);
            fis.close();
        } catch (Exception e) {
            Toast.makeText(References.context, "exc open-setting:" +e.toString(), Toast.LENGTH_LONG).show();
            return null;
        }
        Setting setting = new Setting();
        try {
            String[] set = new String(byteBuffer, Charset.defaultCharset()).split("\n");
            setting.PhoneNo = set[0];
        } catch (Exception e) {
            Toast.makeText(References.context, "exc load-setting:" +e.toString(), Toast.LENGTH_LONG).show();
            return null;
        }
        return setting;
    }
}
