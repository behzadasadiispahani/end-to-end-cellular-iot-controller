package com.isfbehzad.hooshyar.rv;

import android.app.AlarmManager;
import android.app.AlertDialog;
import android.app.FragmentManager;
import android.app.PendingIntent;
import android.content.Context;
import android.content.DialogInterface;
import android.content.Intent;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.graphics.Color;
import android.os.Process;
import android.os.Vibrator;
import android.provider.MediaStore;
import android.support.v4.app.FragmentActivity;
import android.support.v7.widget.RecyclerView;
import android.text.InputFilter;
import android.text.TextUtils;
import android.view.LayoutInflater;
import android.view.Menu;
import android.view.MenuItem;
import android.view.View;
import android.view.ViewGroup;
import android.widget.Button;
import android.widget.EditText;
import android.widget.ImageView;
import android.widget.PopupMenu;
import android.widget.TextView;
import android.widget.Toast;

import com.isfbehzad.hooshyar.MainActivity;
import com.isfbehzad.hooshyar.R;
import com.isfbehzad.hooshyar.db.DeviceDefinitions;
import com.isfbehzad.hooshyar.db.HooshYar;
import com.isfbehzad.hooshyar.db.InputOutput;
import com.isfbehzad.hooshyar.db.Place;
import com.isfbehzad.hooshyar.db.User;
import com.isfbehzad.hooshyar.obj.Device;
import com.isfbehzad.hooshyar.process.BackgroundService;
import com.isfbehzad.hooshyar.process.Interpret;
import com.isfbehzad.hooshyar.process.References;
import com.isfbehzad.hooshyar.ui.DeviceUI;
import com.isfbehzad.hooshyar.ui.MainUI;

import java.util.List;

/**
 * Created by Behzad on 12/04/2020.
 */

public class RVA_Devices extends RecyclerView.Adapter<RVA_Devices.ViewHolder> {

    Context Context;
    public List<HooshYar> hooshYars;
    private LayoutInflater mInflater;
    private ItemClickListener mClickListener;

    public RVA_Devices(Context context, List<HooshYar> hooshYars) {
        this.mInflater = LayoutInflater.from(context);
        this.hooshYars = hooshYars;
        this.Context= context;
    }

    @Override
    public ViewHolder onCreateViewHolder(ViewGroup parent, int viewType) {
        View v = this.mInflater.inflate(R.layout.rv_devices, parent, false);
        return new ViewHolder(v);
    }

    @Override
    public void onBindViewHolder(final ViewHolder holder,  int position) {
        final User user = BackgroundService.getUserToSend(hooshYars.get(holder.getAdapterPosition()).Id);
        if(user == null){return;}
        final Vibrator vib = (Vibrator) References.context.getSystemService(android.content.Context.VIBRATOR_SERVICE);
        Place place = null;
        try {
            place = Place.show(hooshYars.get(position).Id);
        } catch (Exception e) {
        }
        if (place != null && place.Image != null) {
            Bitmap bmp = BitmapFactory.decodeByteArray(place.Image, 0, place.Image.length);
            if (bmp != null) {
                holder.image.setImageBitmap(bmp);
            }
        }
        //if (this.hooshYars.get(position).ImageResource != 0) {
          //  holder.hooshyar.setBackgroundResource(this.hooshYars.get(position).ImageResource);
        //}
        //holder.hooshyar.setTag(this.hooshYars.get(position).Tag);
        if(!hooshYars.get(holder.getAdapterPosition()).FlagIsSynced) {
            holder.hooshyar.setTextColor(Color.LTGRAY);
            holder.hooshyar.setBackgroundResource(R.drawable.shape_rectangle_yellow);
            //region Get Serial Number
            if ((hooshYars.get(holder.getAdapterPosition()).Id != -1) &&
                    TextUtils.isEmpty(hooshYars.get(holder.getAdapterPosition()).SerialNumber)) {
                //TODO: get Serial number , Phone number, Name
                if (References.currentUser.Access == DeviceDefinitions.DEVICE_IO_ACCESS_TYPE_ADMIN ||
                        References.currentUser.Access == DeviceDefinitions.DEVICE_IO_ACCESS_TYPE_MANAGER) {
                    final View[] focusView = {null};
                    final TextView comment = MainUI.devSerialPhoneView.findViewById(R.id.layout_dev_serialno_phoneno_txt_comment);
                    comment.setTypeface(References.TypefaceTitle);
                    //comment.setText("خواهشمندم سریال و سیم کارت دستگاه مورد نظر را وارد نموده و ذخیره نمایید.");
                    final EditText serial = MainUI.devSerialPhoneView.findViewById(R.id.layout_dev_serialno_phoneno_serial_txt);
                    serial.setText(hooshYars.get(holder.getAdapterPosition()).SerialNumber);
                    InputFilter[] filt = new InputFilter[1];
                    filt[0] = new InputFilter.LengthFilter(DeviceDefinitions.DEVICE_SERIAL_SIZE);
                    serial.setFilters(filt);
                    final EditText phone = MainUI.devSerialPhoneView.findViewById(R.id.layout_dev_serialno_phoneno_phone_txt);
                    phone.setText(hooshYars.get(holder.getAdapterPosition()).SimcardNumber);
                    filt = new InputFilter[1];
                    filt[0] = new InputFilter.LengthFilter(DeviceDefinitions.DEVICE_PHONE_NUMBER_SIZE);
                    phone.setFilters(filt);
                    final EditText btSerial = MainUI.devSerialPhoneView.findViewById(R.id.layout_dev_serialno_phoneno_btserial_txt);
                    btSerial .setText(hooshYars.get(holder.getAdapterPosition()).BluetoothSerial);
                    filt = new InputFilter[1];
                    filt[0] = new InputFilter.LengthFilter(DeviceDefinitions.DEVICE_BLUETOOTH_SERIAL_SIZE-1);
                    btSerial .setFilters(filt);
                    final EditText wSerial = MainUI.devSerialPhoneView.findViewById(R.id.layout_dev_serialno_phoneno_wifiserial_txt);
                    wSerial.setText(hooshYars.get(holder.getAdapterPosition()).WiFiSerial);
                    filt = new InputFilter[1];
                    filt[0] = new InputFilter.LengthFilter(DeviceDefinitions.DEVICE_WIFI_SERIAL_SIZE-1);
                    wSerial.setFilters(filt);

                    //region Save
                    Button save = MainUI.devSerialPhoneView.findViewById(R.id.layout_dev_serialno_phoneno_btn_change);
                    save.setOnClickListener(new View.OnClickListener() {
                        @Override
                        public void onClick(View v) {
                            String newserial = serial.getText().toString();
                            String newBtserial = btSerial.getText().toString();
                            String newWserial = wSerial.getText().toString();
                            String newphone = phone.getText().toString();
                            if (newserial.equals(hooshYars.get(holder.getAdapterPosition()).SerialNumber) &&
                                    newphone.equals(hooshYars.get(holder.getAdapterPosition()).SimcardNumber) &&
                                    newBtserial.equals(hooshYars.get(holder.getAdapterPosition()).BluetoothSerial) &&
                                    newWserial.equals(hooshYars.get(holder.getAdapterPosition()).WiFiSerial)) {
                                Toast.makeText(Context, "تغیری مشاهده نشد", Toast.LENGTH_SHORT).show();
                                MainUI.hideDialogLevel1();
                                return;
                            }
                            if (TextUtils.isEmpty(newserial)) {
                                serial.setError("بخش سریال خالی می باشد");
                                focusView[0] = serial;
                                if(vib!=null) {
                                    vib.vibrate(500);
                                }
                                return;
                            }
                            if (newserial.length() < 15) {
                                serial.setError("کاراکترهای بخش سریال کمتر از 15 می باشد");
                                focusView[0] = serial;
                                if(vib!=null) {
                                    vib.vibrate(500);
                                }
                                return;
                            }
                            if (TextUtils.isEmpty(newphone)) {
                                phone.setError("بخش سیم کارت خالی می باشد");
                                focusView[0] = phone;
                                if(vib!=null) {
                                    vib.vibrate(500);
                                }
                                return;
                            }
                            if (TextUtils.isEmpty(newBtserial)) {
                                btSerial.setError("بخش سریال بلوتوث خالی می باشد");
                                focusView[0] = btSerial;
                                if(vib!=null) {
                                    vib.vibrate(500);
                                }
                                return;
                            }
                            if (newBtserial.length() != DeviceDefinitions.DEVICE_BLUETOOTH_SERIAL_SIZE-1){
                                btSerial.setError("سریال بلوتوث می بایست 17 کاراکتر و به صورت اعداد مبنای 16 باشد و با دونقطه جداسازی گردد");
                                focusView[0] = btSerial;
                                if(vib!=null) {
                                    vib.vibrate(500);
                                }
                                return;
                            }
                            if (TextUtils.isEmpty(newWserial)) {
                                wSerial.setError("بخش سریال وای فای خالی می باشد");
                                focusView[0] = wSerial;
                                if(vib!=null) {
                                    vib.vibrate(500);
                                }
                                return;
                            }
                            if (wSerial.length() != DeviceDefinitions.DEVICE_WIFI_SERIAL_SIZE-1){
                                wSerial.setError("سریال وای فای می بایست 17 کاراکتر و به صورت اعداد مبنای 16 باشد و با دونقطه جداسازی گردد");
                                focusView[0] = wSerial;
                                if(vib!=null) {
                                    vib.vibrate(500);
                                }
                                return;
                            }
                            if (!newserial.equals(hooshYars.get(holder.getAdapterPosition()).SerialNumber)) {
                                long ret = HooshYar.updateSerial(hooshYars.get(holder.getAdapterPosition()).Name, newserial, newphone,newBtserial,newWserial);
                                if (ret > 0) {

                                    hooshYars.get(holder.getAdapterPosition()).SerialNumber = newserial;
                                    hooshYars.get(holder.getAdapterPosition()).SimcardNumber = newphone;
                                    hooshYars.get(holder.getAdapterPosition()).BluetoothSerial = newBtserial;
                                    hooshYars.get(holder.getAdapterPosition()).WiFiSerial = newWserial;

                                    Toast.makeText(Context, "سریال های ارتباطی و شماره سیم کارت ذخیره شد، برنامه نیازمند همگام سازی با دستگاه می باشد.", Toast.LENGTH_LONG).show();
                                    Toast.makeText(Context, "خواهشمندم منتظر پاسخ دستگاه بمانید.", Toast.LENGTH_LONG).show();
                                }
                            }
                            else if (!newBtserial.equals(hooshYars.get(holder.getAdapterPosition()).BluetoothSerial)) {
                                long ret = HooshYar.updateSerial(hooshYars.get(holder.getAdapterPosition()).Name, newserial, newphone,newBtserial,newWserial);
                                if (ret > 0) {

                                    hooshYars.get(holder.getAdapterPosition()).SerialNumber = newserial;
                                    hooshYars.get(holder.getAdapterPosition()).SimcardNumber = newphone;
                                    hooshYars.get(holder.getAdapterPosition()).BluetoothSerial = newBtserial;
                                    hooshYars.get(holder.getAdapterPosition()).WiFiSerial = newWserial;

                                    Toast.makeText(Context, "سریال های ارتباطی و شماره سیم کارت ذخیره شد، برنامه نیازمند همگام سازی با دستگاه می باشد.", Toast.LENGTH_LONG).show();
                                    Toast.makeText(Context, "خواهشمندم منتظر پاسخ دستگاه بمانید.", Toast.LENGTH_LONG).show();
                                }
                            }
                            else if (!newWserial.equals(hooshYars.get(holder.getAdapterPosition()).WiFiSerial)) {
                                long ret = HooshYar.updateSerial(hooshYars.get(holder.getAdapterPosition()).Name, newserial, newphone,newBtserial,newWserial);
                                if (ret > 0) {

                                    hooshYars.get(holder.getAdapterPosition()).SerialNumber = newserial;
                                    hooshYars.get(holder.getAdapterPosition()).SimcardNumber = newphone;
                                    hooshYars.get(holder.getAdapterPosition()).BluetoothSerial = newBtserial;
                                    hooshYars.get(holder.getAdapterPosition()).WiFiSerial = newWserial;

                                    Toast.makeText(Context, "سریال های ارتباطی و شماره سیم کارت ذخیره شد، برنامه نیازمند همگام سازی با دستگاه می باشد.", Toast.LENGTH_LONG).show();
                                    Toast.makeText(Context, "خواهشمندم منتظر پاسخ دستگاه بمانید.", Toast.LENGTH_LONG).show();
                                }
                            }
                            if (!newphone.equals(hooshYars.get(holder.getAdapterPosition()).SimcardNumber)) {
                                long ret = HooshYar.updateSimcardNumber(hooshYars.get(holder.getAdapterPosition()).Name,newphone,
                                        System.currentTimeMillis(),DeviceDefinitions.SYNCHRONIZE_DEVICE_WAIT_HW);
                                if (ret > 0) {
                                    hooshYars.get(holder.getAdapterPosition()).SimcardNumber = newphone;
                                    Interpret.CommandSetSimcard(BackgroundService.IMEI,hooshYars.get(holder.getAdapterPosition()),user);
                                    Toast.makeText(Context, "شماره سیم کارت ذخیره شد، خواهشمندم منتظر پاسخ دستگاه بمانید.", Toast.LENGTH_LONG).show();
                                }
                            }
                            Intent intent = new Intent(Context, MainActivity.class);
                            int mPendingIntentId = 22;
                            PendingIntent mPendingIntent = PendingIntent.getActivity(Context, mPendingIntentId, intent, PendingIntent.FLAG_CANCEL_CURRENT);
                            AlarmManager mgr = (AlarmManager) Context.getSystemService(Context.ALARM_SERVICE);
                            if(mgr!= null) {
                                mgr.set(AlarmManager.RTC, System.currentTimeMillis() + 500, mPendingIntent);
                                Process.killProcess(Process.myPid());
                                System.exit(1);
                            }
                            MainUI.hideDialogLevel1();
                        }
                    });
                    //endregion Save

                    MainUI.showDialogLevel1(MainUI.devSerialPhoneView, Context);
                }
            }
            //endregion Get Serial Number

        }else
        {
            holder.hooshyar.setTextColor(Color.YELLOW);
            holder.hooshyar.setBackgroundResource(R.drawable.style_btn_green);
        }
        holder.hooshyar.setText(this.hooshYars.get(position).Name);

        //region hooshyar OnClick
        holder.hooshyar.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                if(hooshYars.get(holder.getAdapterPosition()).Id != -1 ) {
                    if(!hooshYars.get(holder.getAdapterPosition()).FlagIsSynced) {
                        Toast.makeText(Context, "پیکربندی دستگاه در دسترس نمی باشد", Toast.LENGTH_SHORT).show();
                        Toast.makeText(Context, "خواهشمندم تا همگام سازی نرم افزار با دستگاه منتظر بمانید", Toast.LENGTH_LONG).show();
                        if(vib!=null) {
                            vib.vibrate(500);
                        }
                        return;
                    }
                    if(References.currentUser.Access == DeviceDefinitions.DEVICE_IO_ACCESS_TYPE_ADMIN||
                            References.currentUser.Access == DeviceDefinitions.DEVICE_IO_ACCESS_TYPE_MANAGER||
                            References.currentUser.Access == DeviceDefinitions.DEVICE_IO_ACCESS_TYPE_EXECUTE||
                            References.currentUser.Access == DeviceDefinitions.DEVICE_IO_ACCESS_TYPE_MONITOR) {
                        References.currentDevice = hooshYars.get(holder.getAdapterPosition());
                        if(References.currentDevice == null) {
                            return;
                        }
                        References.fragmentReplace(DeviceUI.class, References.fragManager);
                        if(vib!=null) {
                            vib.vibrate(100);
                        }
                    }
                    else
                    {
                        Toast.makeText(Context, "شما مجوز ورود به برگه ی پیکربندی دستگاه را ندارید", Toast.LENGTH_SHORT).show();
                        if(vib!=null) {
                            vib.vibrate(500);
                        }
                    }
                }
                else
                {
                    if(References.currentUser.Access == DeviceDefinitions.DEVICE_IO_ACCESS_TYPE_ADMIN||
                            References.currentUser.Access == DeviceDefinitions.DEVICE_IO_ACCESS_TYPE_MANAGER) {
                        //TODO: NEW Device
                    }else
                    {
                        Toast.makeText(Context, "شما مجوز افزودن دستگاه را ندارید", Toast.LENGTH_SHORT).show();
                        if(vib!=null) {
                            vib.vibrate(500);
                        }
                    }
                }

            }
        });
        //endregion hooshyar OnClick

        //region hooshyar OnLongClick
        holder.hooshyar.setOnLongClickListener(new View.OnLongClickListener() {
            @Override
            public boolean onLongClick(View v) {
                if (hooshYars.get(holder.getAdapterPosition()).Id != -1) {
                    PopupMenu popup = new PopupMenu(Context, v);
                    if(hooshYars.get(holder.getAdapterPosition()).FlagIsSynced) {
                        popup.getMenu().add(Menu.NONE, 1, 0, "ویرایش نام دستگاه");
                    }
                    popup.getMenu().add(Menu.NONE, 2, 0, "ویرایش سریال و تلفن دستگاه");
                    popup.setOnMenuItemClickListener(new PopupMenu.OnMenuItemClickListener() {
                        @Override
                        public boolean onMenuItemClick(MenuItem item) {
                            switch (item.getItemId()) {
                                case 1: {
                                    //region Change Name
                                    if (References.currentUser.Access == DeviceDefinitions.DEVICE_IO_ACCESS_TYPE_ADMIN ||
                                            References.currentUser.Access == DeviceDefinitions.DEVICE_IO_ACCESS_TYPE_MANAGER) {
                                        if(vib!=null) {
                                            vib.vibrate(300);
                                        }
                                        final TextView layout_dev_name_txt_comment = (TextView) MainUI.devNameView.findViewById(R.id.layout_dev_name_txt_comment);
                                        layout_dev_name_txt_comment.setText("درصورت تمایل نام دستگاه را تغیر داده و ذخیره نمایید.");
                                        final EditText layout_dev_name_txt = (EditText) MainUI.devNameView.findViewById(R.id.layout_dev_name_txt);
                                        InputFilter[] filt = new InputFilter[1];
                                        filt[0] = new InputFilter.LengthFilter(DeviceDefinitions.DEVICE_NAME_SIZE);
                                        layout_dev_name_txt.setFilters(filt);
                                        layout_dev_name_txt.setText(holder.hooshyar.getText().toString());
                                        Button layout_dev_name_btn_change = (Button) MainUI.devNameView.findViewById(R.id.layout_dev_name_btn_change);
                                        layout_dev_name_btn_change.setOnClickListener(new View.OnClickListener() {
                                            @Override
                                            public void onClick(View v) {
                                                String newName = layout_dev_name_txt.getText().toString();
                                                if (!TextUtils.isEmpty(newName)) {
                                                    long ret = HooshYar.updateName(hooshYars.get(holder.getAdapterPosition()).Name, newName,
                                                            true,System.currentTimeMillis(), DeviceDefinitions.SYNCHRONIZE_DEVICE_WAIT_HW);
                                                    if (ret > 0) {
                                                        hooshYars.get(holder.getAdapterPosition()).Name = newName;
                                                        Interpret.CommandSetName(BackgroundService.IMEI,hooshYars.get(holder.getAdapterPosition()),user);
                                                        Toast.makeText(Context, "نام دستگاه ذخیره شد، خواهشمندم منتظر پاسخ دستگاه بمانید.", Toast.LENGTH_LONG).show();
                                                        holder.hooshyar.setText(newName);
                                                    }
                                                }
                                                MainUI.hideDialogLevel1();
                                            }
                                        });
                                        MainUI.showDialogLevel1(MainUI.devNameView, Context);
                                        return true;
                                    } else {
                                        Toast.makeText(Context, "شما مجوز تغیر نام دستگاه را ندارید", Toast.LENGTH_SHORT).show();
                                        if(vib!=null) {
                                            vib.vibrate(500);
                                        }
                                        return false;
                                    }
                                    //endregion Change Name
                                }
                                case 2: {
                                    //region Get Serial Number
                                    if (References.currentUser.Access == DeviceDefinitions.DEVICE_IO_ACCESS_TYPE_ADMIN ||
                                            References.currentUser.Access == DeviceDefinitions.DEVICE_IO_ACCESS_TYPE_MANAGER) {
                                        final View[] focusView = {null};
                                        final TextView comment = MainUI.devSerialPhoneView.findViewById(R.id.layout_dev_serialno_phoneno_txt_comment);
                                        comment.setTypeface(References.TypefaceTitle);
                                        //comment.setText("خواهشمندم سریال و سیم کارت دستگاه مورد نظر را وارد نموده و ذخیره نمایید.");
                                        final EditText serial = MainUI.devSerialPhoneView.findViewById(R.id.layout_dev_serialno_phoneno_serial_txt);
                                        serial.setText(hooshYars.get(holder.getAdapterPosition()).SerialNumber);
                                        InputFilter[] filt = new InputFilter[1];
                                        filt[0] = new InputFilter.LengthFilter(DeviceDefinitions.DEVICE_SERIAL_SIZE);
                                        serial.setFilters(filt);
                                        final EditText phone = MainUI.devSerialPhoneView.findViewById(R.id.layout_dev_serialno_phoneno_phone_txt);
                                        phone.setText(hooshYars.get(holder.getAdapterPosition()).SimcardNumber);
                                        filt = new InputFilter[1];
                                        filt[0] = new InputFilter.LengthFilter(DeviceDefinitions.DEVICE_PHONE_NUMBER_SIZE);
                                        phone.setFilters(filt);
                                        final EditText btSerial = MainUI.devSerialPhoneView.findViewById(R.id.layout_dev_serialno_phoneno_btserial_txt);
                                        btSerial.setText(hooshYars.get(holder.getAdapterPosition()).BluetoothSerial);
                                        filt = new InputFilter[1];
                                        filt[0] = new InputFilter.LengthFilter(DeviceDefinitions.DEVICE_BLUETOOTH_SERIAL_SIZE-1);
                                        btSerial.setFilters(filt);
                                        final EditText wSerial = MainUI.devSerialPhoneView.findViewById(R.id.layout_dev_serialno_phoneno_wifiserial_txt);
                                        wSerial.setText(hooshYars.get(holder.getAdapterPosition()).WiFiSerial);
                                        filt = new InputFilter[1];
                                        filt[0] = new InputFilter.LengthFilter(DeviceDefinitions.DEVICE_WIFI_SERIAL_SIZE-1);
                                        wSerial.setFilters(filt);

                                        //region Save
                                        Button save = MainUI.devSerialPhoneView.findViewById(R.id.layout_dev_serialno_phoneno_btn_change);
                                        save.setOnClickListener(new View.OnClickListener() {
                                            @Override
                                            public void onClick(View v) {
                                                String newserial = serial.getText().toString();
                                                String newBtserial = btSerial.getText().toString();
                                                String newWserial = wSerial.getText().toString();
                                                String newphone = phone.getText().toString();
                                                if (newserial.equals(hooshYars.get(holder.getAdapterPosition()).SerialNumber) &&
                                                        newphone.equals(hooshYars.get(holder.getAdapterPosition()).SimcardNumber) &&
                                                        newBtserial.equals(hooshYars.get(holder.getAdapterPosition()).BluetoothSerial) &&
                                                        newWserial.equals(hooshYars.get(holder.getAdapterPosition()).WiFiSerial)) {
                                                    Toast.makeText(Context, "تغیری مشاهده نشد", Toast.LENGTH_SHORT).show();
                                                    MainUI.hideDialogLevel1();
                                                    return;
                                                }
                                                if (TextUtils.isEmpty(newserial)) {
                                                    serial.setError("بخش سریال خالی می باشد");
                                                    focusView[0] = serial;
                                                    if(vib!=null) {
                                                        vib.vibrate(500);
                                                    }
                                                    return;
                                                }
                                                if (newserial.length() < 15) {
                                                    serial.setError("کاراکترهای بخش سریال کمتر از 15 می باشد");
                                                    focusView[0] = serial;
                                                    if(vib!=null) {
                                                        vib.vibrate(500);
                                                    }
                                                    return;
                                                }
                                                if (TextUtils.isEmpty(newphone)) {
                                                    phone.setError("بخش سیم کارت خالی می باشد");
                                                    focusView[0] = phone;
                                                    if(vib!=null) {
                                                        vib.vibrate(500);
                                                    }
                                                    return;
                                                }
                                                if (TextUtils.isEmpty(newBtserial)) {
                                                    btSerial.setError("بخش سریال بلوتوث خالی می باشد");
                                                    focusView[0] = btSerial;
                                                    if(vib!=null) {
                                                        vib.vibrate(500);
                                                    }
                                                    return;
                                                }
                                                if (newBtserial.length() != DeviceDefinitions.DEVICE_BLUETOOTH_SERIAL_SIZE-1){
                                                    btSerial.setError("سریال بلوتوث می بایست 17 کاراکتر و به صورت اعداد مبنای 16 باشد و با دونقطه جداسازی گردد");
                                                    focusView[0] = btSerial;
                                                    if(vib!=null) {
                                                        vib.vibrate(500);
                                                    }
                                                    return;
                                                }
                                                if (TextUtils.isEmpty(newWserial)) {
                                                    wSerial.setError("بخش سریال وای فای خالی می باشد");
                                                    focusView[0] = wSerial;
                                                    if(vib!=null) {
                                                        vib.vibrate(500);
                                                    }
                                                    return;
                                                }
                                                if (wSerial.length() != DeviceDefinitions.DEVICE_WIFI_SERIAL_SIZE-1){
                                                    wSerial.setError("سریال وای فای می بایست 17 کاراکتر و به صورت اعداد مبنای 16 باشد و با دونقطه جداسازی گردد");
                                                    focusView[0] = wSerial;
                                                    if(vib!=null) {
                                                        vib.vibrate(500);
                                                    }
                                                    return;
                                                }
                                                if (!newserial.equals(hooshYars.get(holder.getAdapterPosition()).SerialNumber)) {
                                                    long ret = HooshYar.updateSerial(hooshYars.get(holder.getAdapterPosition()).Name, newserial, newphone,newBtserial,newWserial);
                                                    if (ret > 0) {

                                                        hooshYars.get(holder.getAdapterPosition()).SerialNumber = newserial;
                                                        hooshYars.get(holder.getAdapterPosition()).SimcardNumber = newphone;
                                                        hooshYars.get(holder.getAdapterPosition()).BluetoothSerial = newBtserial;
                                                        hooshYars.get(holder.getAdapterPosition()).WiFiSerial = newWserial;

                                                        Toast.makeText(Context, "سریال های ارتباطی و شماره سیم کارت ذخیره شد، برنامه نیازمند همگام سازی با دستگاه می باشد.", Toast.LENGTH_LONG).show();
                                                        Toast.makeText(Context, "خواهشمندم منتظر پاسخ دستگاه بمانید.", Toast.LENGTH_LONG).show();
                                                    }
                                                }
                                                if (!newBtserial.equals(hooshYars.get(holder.getAdapterPosition()).BluetoothSerial)) {
                                                    long ret = HooshYar.updateSerial(hooshYars.get(holder.getAdapterPosition()).Name, newserial, newphone,newBtserial,newWserial);
                                                    if (ret > 0) {

                                                        hooshYars.get(holder.getAdapterPosition()).SerialNumber = newserial;
                                                        hooshYars.get(holder.getAdapterPosition()).SimcardNumber = newphone;
                                                        hooshYars.get(holder.getAdapterPosition()).BluetoothSerial = newBtserial;
                                                        hooshYars.get(holder.getAdapterPosition()).WiFiSerial = newWserial;

                                                        Toast.makeText(Context, "سریال های ارتباطی و شماره سیم کارت ذخیره شد، برنامه نیازمند همگام سازی با دستگاه می باشد.", Toast.LENGTH_LONG).show();
                                                        Toast.makeText(Context, "خواهشمندم منتظر پاسخ دستگاه بمانید.", Toast.LENGTH_LONG).show();
                                                    }
                                                }
                                                if (!newWserial.equals(hooshYars.get(holder.getAdapterPosition()).WiFiSerial)) {
                                                    long ret = HooshYar.updateSerial(hooshYars.get(holder.getAdapterPosition()).Name, newserial, newphone,newBtserial,newWserial);
                                                    if (ret > 0) {

                                                        hooshYars.get(holder.getAdapterPosition()).SerialNumber = newserial;
                                                        hooshYars.get(holder.getAdapterPosition()).SimcardNumber = newphone;
                                                        hooshYars.get(holder.getAdapterPosition()).BluetoothSerial = newBtserial;
                                                        hooshYars.get(holder.getAdapterPosition()).WiFiSerial = newWserial;

                                                        Toast.makeText(Context, "سریال های ارتباطی و شماره سیم کارت ذخیره شد، برنامه نیازمند همگام سازی با دستگاه می باشد.", Toast.LENGTH_LONG).show();
                                                        Toast.makeText(Context, "خواهشمندم منتظر پاسخ دستگاه بمانید.", Toast.LENGTH_LONG).show();
                                                    }
                                                }
                                                if (!newphone.equals(hooshYars.get(holder.getAdapterPosition()).SimcardNumber)) {
                                                    long ret = HooshYar.updateSimcardNumber(hooshYars.get(holder.getAdapterPosition()).Name,newphone,
                                                            System.currentTimeMillis(),DeviceDefinitions.SYNCHRONIZE_DEVICE_WAIT_HW);
                                                    if (ret > 0) {
                                                        hooshYars.get(holder.getAdapterPosition()).SimcardNumber = newphone;
                                                        Interpret.CommandSetSimcard(BackgroundService.IMEI,hooshYars.get(holder.getAdapterPosition()),user);
                                                        Toast.makeText(Context, "شماره سیم کارت ذخیره شد، خواهشمندم منتظر پاسخ دستگاه بمانید.", Toast.LENGTH_LONG).show();
                                                    }
                                                }
                                                Intent intent = new Intent(Context, MainActivity.class);
                                                int mPendingIntentId = 22;
                                                PendingIntent mPendingIntent = PendingIntent.getActivity(Context, mPendingIntentId, intent, PendingIntent.FLAG_CANCEL_CURRENT);
                                                AlarmManager mgr = (AlarmManager) Context.getSystemService(Context.ALARM_SERVICE);
                                                if(mgr != null) {
                                                    mgr.set(AlarmManager.RTC, System.currentTimeMillis() + 500, mPendingIntent);
                                                    Process.killProcess(Process.myPid());
                                                    System.exit(1);
                                                }
                                                MainUI.hideDialogLevel1();
                                            }
                                        });
                                        //endregion Save

                                        MainUI.showDialogLevel2(MainUI.devSerialPhoneView, Context);
                                        return true;
                                    }else {
                                        Toast.makeText(Context, "شما مجوز ورود به برگه ی پیکربندی دستگاه را ندارید", Toast.LENGTH_SHORT).show();
                                        if(vib!=null) {
                                            vib.vibrate(500);
                                        }
                                    }
                                    return false;
                                    //endregion Get Serial Number
                                }
                            }
                            return false;
                        }
                    });
                    popup.show();

                    //if(!hooshYars.get(position).IsSynced) {

                    //Toast.makeText(Context, "پیکربندی دستگاه در دسترس نمی باشد", Toast.LENGTH_SHORT).show();
                    //Toast.makeText(Context, "خواهشمندم تا همگام سازی نرم افزار با دستگاه منتظر بمانید", Toast.LENGTH_LONG).show();
                    //vib.vibrate(500);
                    //  return true;
                    //}
                    return true;
                }
                /*
                else {
                    if (References.currentUser.Access == DeviceDefinitions.DEVICE_IO_ACCESS_TYPE_ADMIN ||
                            References.currentUser.Access == DeviceDefinitions.DEVICE_IO_ACCESS_TYPE_MANAGER) {
                        //NEW Device
                    } else {
                        Toast.makeText(Context, "شما مجوز افزودن دستگاه را ندارید", Toast.LENGTH_SHORT).show();
                        vib.vibrate(500);
                        return false;
                    }
                }
                */
                return false;
            }
        });
        //endregion hooshyar OnLongClick

        //region Image OnClick
        if(hooshYars.get(holder.getAdapterPosition()).Id != -1 ) {
            final Place finalPlace = place;
            holder.image.setOnClickListener(new View.OnClickListener(){
                @Override
                public void onClick(View v) {
                    ImageView img = MainUI.imageView.findViewById(R.id.layout_image_src);
                    if (finalPlace != null && finalPlace.Image != null) {
                        Bitmap bmp = BitmapFactory.decodeByteArray(finalPlace.Image, 0, finalPlace.Image.length);
                        if (bmp != null) {
                            img.setImageBitmap(bmp);
                            MainUI.showDialogLevel1(MainUI.imageView, Context);
                        }
                    }
                }
            });
        }
        //endregion Image OnClick

        //region Image OnLongClick
        if(hooshYars.get(holder.getAdapterPosition()).Id != -1 ) {
            final Place finalPlace1 = place;
            holder.image.setOnLongClickListener(new View.OnLongClickListener() {
                @Override
                public boolean onLongClick(View v) {
                    if(References.currentUser.Access == DeviceDefinitions.DEVICE_IO_ACCESS_TYPE_ADMIN||
                            References.currentUser.Access == DeviceDefinitions.DEVICE_IO_ACCESS_TYPE_MANAGER) {
                    } else {
                        Toast.makeText(Context, "شما مجوز ورود به برگه ی پیکربندی دستگاه را ندارید", Toast.LENGTH_SHORT).show();
                        if(vib!=null) {
                            vib.vibrate(500);
                        }
                        return false;
                    }

                    References.currentDevice = hooshYars.get(holder.getAdapterPosition());
                    PopupMenu popup = new PopupMenu(Context, v);
                    popup.getMenu().add(Menu.NONE, 1, 0, "بارگذاری عکس محل از حافظه");
                    popup.getMenu().add(Menu.NONE, 2, 0, "بارگذاری عکس محل از دوربین");
                    popup.getMenu().add(Menu.NONE, 3, 0, "دریافت عکس");
                    popup.getMenu().add(Menu.NONE, 4, 0, "پاک کردن عکس");
                    popup.setOnMenuItemClickListener(new PopupMenu.OnMenuItemClickListener() {
                        @Override
                        public boolean onMenuItemClick(MenuItem item) {
                            switch (item.getItemId()) {
                                case 1: {
                                    //region External Memory Image
                                    //MainUI.collapseExpand1 = true;
                                    //MainUI.collapse(MainUI.ui_main_lay_rabbon_places, false);
                                    //MainUI.collapseExpand1 = false;
                                    Intent pickPhoto = new Intent(Intent.ACTION_PICK,
                                            android.provider.MediaStore.Images.Media.EXTERNAL_CONTENT_URI);
                                    ((FragmentActivity) Context).startActivityForResult(pickPhoto, hooshYars.get(holder.getAdapterPosition()).IdPlace);

                                    //endregion External Memory Image
                                    break;
                                }
                                case 2: {
                                    //region Camera
                                    //MainUI.collapseExpand1 = true;
                                    //MainUI.collapse(MainUI.ui_main_lay_rabbon_places, false);
                                    //MainUI.collapseExpand1 = false;
                                    Intent pickPhoto = new Intent(MediaStore.ACTION_IMAGE_CAPTURE);
                                    ((FragmentActivity) Context).startActivityForResult(pickPhoto, hooshYars.get(holder.getAdapterPosition()).IdPlace);

                                    //endregion Camera
                                    break;
                                }
                                case 3: {
                                    //region Retrieve Image
                                    AlertDialog.Builder bld = new AlertDialog.Builder(Context);
                                    bld.setCancelable(false);
                                    bld.setNegativeButton("بازگشت", new DialogInterface.OnClickListener() {
                                        @Override
                                        public void onClick(DialogInterface dialog, int which) {
                                        }
                                    });
                                    StringBuilder str = new StringBuilder();
                                    str.append(String.format("%s\n", ""));
                                    str.append(String.format("%s\n", "آیا می خواهید عکس محل نصب از دستگاه دریافت گردد؟"));
                                    bld.setMessage(str.toString());
                                    bld.setPositiveButton("آری", new DialogInterface.OnClickListener() {
                                        @Override
                                        public void onClick(DialogInterface dialog, int which) {
                                            try {
                                                Interpret.CommandGet(BackgroundService.IMEI,
                                                        References.currentDevice,
                                                        user,
                                                        DeviceDefinitions.INTERPRET_COMMANDS_PLACE_IMAGE,
                                                        DeviceDefinitions.DEVICE_IO_PRIORITY_NORM);

                                            } catch (Exception e) {
                                            }
                                        }
                                    });
                                    bld.show();
                                    //endregion Retrieve Image
                                    break;
                                }
                                case 4: {
                                    //region Remove Image
                                    AlertDialog.Builder bld = new AlertDialog.Builder(Context);
                                    bld.setCancelable(false);
                                    bld.setNegativeButton("بازگشت", new DialogInterface.OnClickListener() {
                                        @Override
                                        public void onClick(DialogInterface dialog, int which) {
                                        }
                                    });
                                    StringBuilder str = new StringBuilder();
                                    str.append(String.format("%s\n", ""));
                                    str.append(String.format("%s\n", "آیا می خواهید عکس محل نصب از دستگاه پاک گردد؟"));
                                    bld.setMessage(str.toString());
                                    bld.setPositiveButton("آری", new DialogInterface.OnClickListener() {
                                        @Override
                                        public void onClick(DialogInterface dialog, int which) {
                                            try {
                                                long up =Place.updateImage(finalPlace1.Name,null,System.currentTimeMillis(),
                                                        DeviceDefinitions.SYNCHRONIZE_DEVICE_WAIT_HW);
                                                if(up>0) {
                                                    Interpret.CommandSetPlaceImage(BackgroundService.IMEI,
                                                            References.currentDevice, user);
                                                }
                                            } catch (Exception e) {
                                            }
                                        }
                                    });
                                    bld.show();
                                    //endregion Remove Image
                                    break;
                                }
                            }
                            return false;
                        }
                    });
                    popup.show();
                    return false;
                }
            });
        }
        //endregion Image OnLongClick
    }

    @Override
    public int getItemCount() {
        return this.hooshYars.size();
    }

    public HooshYar getItem(int position) {
        return hooshYars.get(position);
    }

    public void setClickListener(ItemClickListener itemClickListener) {
        this.mClickListener = itemClickListener;
    }

    public interface ItemClickListener {
        void onItemClick(View view, int position);
    }

    public class ViewHolder extends RecyclerView.ViewHolder implements View.OnClickListener {
        Button hooshyar;
        ImageView image;

        public ViewHolder(View itemView) {
            super(itemView);
            this.hooshyar = itemView.findViewById(R.id.rv_devices_btn);
            this.image = itemView.findViewById(R.id.rv_devices_img);
            itemView.setOnClickListener(this);
        }

        @Override
        public void onClick(View view) {
            if (mClickListener != null) mClickListener.onItemClick(view, getAdapterPosition());
        }
    }
}
