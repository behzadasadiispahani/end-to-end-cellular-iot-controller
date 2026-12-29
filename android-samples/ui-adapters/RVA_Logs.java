package com.isfbehzad.hooshyar.rv;

import android.app.AlertDialog;
import android.content.Context;
import android.content.DialogInterface;
import android.graphics.Color;
import android.os.Vibrator;
import android.support.v7.widget.RecyclerView;
import android.view.LayoutInflater;
import android.view.View;
import android.view.ViewGroup;
import android.widget.ImageView;
import android.widget.TextView;
import android.widget.Toast;

import com.ibm.icu.util.TimeZone;
import com.ibm.icu.util.ULocale;
import com.isfbehzad.hooshyar.R;
import com.isfbehzad.hooshyar.db.DeviceDefinitions;
import com.isfbehzad.hooshyar.db.Event;
import com.isfbehzad.hooshyar.db.HooshYar;
import com.isfbehzad.hooshyar.process.PersianTime;
import com.isfbehzad.hooshyar.process.References;
import com.isfbehzad.hooshyar.ui.MainUI;

import java.util.ArrayList;
import com.ibm.icu.util.Calendar;
import java.util.List;

/**
 * Created by Behzad on 12/04/2020.
 */

public class RVA_Logs extends RecyclerView.Adapter<RVA_Logs.ViewHolder> {

    public List<Event> Events;

    private LayoutInflater mInflater;
    private ItemClickListener mClickListener;
    private Context Context;

    public RVA_Logs(Context context, List<Event> logs) {
        this.Context = context;
        this.mInflater = LayoutInflater.from(context);
        this.Events = logs;
    }

    @Override
    public ViewHolder onCreateViewHolder(ViewGroup parent, int viewType) {
        View v = this.mInflater.inflate(R.layout.rv_logs, parent, false);
        return new ViewHolder(v);
    }

    @Override
    public void onBindViewHolder(final ViewHolder holder,  int position) {
        final Vibrator vib = (Vibrator) Context.getSystemService(android.content.Context.VIBRATOR_SERVICE);

        String text = Events.get(holder.getAdapterPosition()).Content;
        long Datetime = Events.get(holder.getAdapterPosition()).EventTime;
        int color = 0xFFFFFF;
        switch (Events.get(holder.getAdapterPosition()).Priority) {
            case DeviceDefinitions.DEVICE_IO_PRIORITY_HIGH:
                color = Color.RED;
                break;
            case DeviceDefinitions.DEVICE_IO_PRIORITY_MIDD:
                color = Color.rgb(0x00,0xA0,0x50);
                break;
            case DeviceDefinitions.DEVICE_IO_PRIORITY_LOW:
            default:
                color = Color.BLUE;
                break;
        }

        Calendar cal = Calendar.getInstance(TimeZone.getTimeZone("GMT"),new ULocale("fa_IR@calendar=persian"));
        cal.setTimeInMillis(Datetime);
        try {
            HooshYar hooshYar = HooshYar.show(Events.get(holder.getAdapterPosition()).IdHooshyar);
            if(hooshYar!= null) {
                holder.Device.setText(String.format("%s", hooshYar.Name));
                holder.Device.setTypeface(References.TypefaceText);
            }
        } catch (Exception e) {
        }
        holder.User.setTypeface(References.TypefaceText);
        holder.User.setText(String.format("%s",Events.get(holder.getAdapterPosition()).User));

        holder.Title.setTypeface(References.TypefaceText);
        holder.Title.setText(String.format("%s",Events.get(holder.getAdapterPosition()).Title));

        holder.Text.setTypeface(References.TypefaceText);
        holder.Text.setTag(Events.get(holder.getAdapterPosition()).Id);
        holder.Text.setText(String.format("%s",text));
        holder.Text.setTextColor(Color.BLACK);

        holder.Date.setTypeface(References.TypefaceTitle);
        holder.Date.setText(String.format("%s", PersianTime.toString(Datetime)));

        holder.Date.setTextColor(color);
        //holder.Text.setTextColor(Color.BLACK);

        holder.Image.setTag(Events.get(holder.getAdapterPosition()).Id);
        holder.Image.setImageResource(android.R.drawable.presence_online);
        holder.Image.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                holder.Image.setImageResource(android.R.drawable.presence_online);
                AlertDialog.Builder bld = new AlertDialog.Builder(Context);
                bld.setMessage("این رویداد پنهان خواهد شد.");
                bld.setNegativeButton("بازگشت", new DialogInterface.OnClickListener() {
                    @Override
                    public void onClick(DialogInterface dialog, int which) {
                    }
                });
                bld.setPositiveButton("پنهان کن", new DialogInterface.OnClickListener() {
                    @Override
                    public void onClick(DialogInterface dialog, int which) {
                        long ret = Event.updateSeen(Events.get(holder.getAdapterPosition()).Id,false);
                        if (ret > 0) {
                            holder.Image.setImageResource(android.R.drawable.presence_offline);
                            //Toast.makeText(Context, "رویداد پنهان خواهد شد", Toast.LENGTH_SHORT).show();
                            if(vib!=null) {
                                vib.vibrate(100);
                            }
                        }
                    }
                });
                if (References.currentUser.Access == DeviceDefinitions.DEVICE_IO_ACCESS_TYPE_ADMIN ||
                        References.currentUser.Access == DeviceDefinitions.DEVICE_IO_ACCESS_TYPE_MANAGER) {
                    bld.show();
                } else {
                    Toast.makeText(Context, "شما مجوز این کار را ندارید", Toast.LENGTH_SHORT).show();
                    if(vib!=null) {
                        vib.vibrate(500);
                    }
                }
            }
        });
    }

    @Override
    public int getItemCount() {
        return this.Events.size();
    }

    public Event getItem(int position) {
        return this.Events.get(position);
    }

    public void setClickListener(ItemClickListener itemClickListener) {
        this.mClickListener = itemClickListener;
    }

    public interface ItemClickListener {
        void onItemClick(View view, int position);
    }

    public class ViewHolder extends RecyclerView.ViewHolder implements View.OnClickListener {
        public TextView User;
        public TextView Device;
        public TextView Title;
        public TextView Text;
        public TextView Date;
        public ImageView Image;

        public ViewHolder(View itemView) {
            super(itemView);
            this.User = itemView.findViewById(R.id.rv_logs_user);
            this.Device = itemView.findViewById(R.id.rv_logs_device);
            this.Title = itemView.findViewById(R.id.rv_logs_title);
            this.Text = itemView.findViewById(R.id.rv_logs_txt);
            this.Date = itemView.findViewById(R.id.rv_logs_date);
            this.Image= itemView.findViewById(R.id.rv_logs_img);
            itemView.setOnClickListener(this);
        }

        @Override
        public void onClick(View view) {
            if (mClickListener != null) mClickListener.onItemClick(view, getAdapterPosition());
        }
    }
}
