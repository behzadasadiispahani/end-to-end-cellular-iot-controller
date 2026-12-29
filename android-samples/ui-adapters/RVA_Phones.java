package com.isfbehzad.hooshyar.rv;

import android.app.Activity;
import android.content.Context;
import android.content.Intent;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.net.Uri;
import android.support.v7.widget.RecyclerView;
import android.view.LayoutInflater;
import android.view.View;
import android.view.ViewGroup;
import android.widget.Button;
import android.widget.EditText;
import android.widget.ImageView;
import android.widget.TextView;

import com.isfbehzad.hooshyar.R;
import com.isfbehzad.hooshyar.obj.Phone;
import com.isfbehzad.hooshyar.obj.Place;
import com.isfbehzad.hooshyar.ui.MainUI;

import java.util.List;
import java.util.Map;

/**
 * Created by Behzad on 12/04/2020.
 */

public class RVA_Phones extends RecyclerView.Adapter<RVA_Phones.ViewHolder> {
    public Context Context;
    public List<Phone> Phones;

    private LayoutInflater mInflater;
    private ItemClickListener mClickListener;

    public RVA_Phones(Context context, List<Phone> phones) {
        this.mInflater = LayoutInflater.from(context);
        this.Context= context;
        this.Phones = phones;
    }

    @Override
    public ViewHolder onCreateViewHolder(ViewGroup parent, int viewType) {
        View v = this.mInflater.inflate(R.layout.rv_phones, parent, false);
        return new ViewHolder(v);
    }

    @Override
    public void onBindViewHolder(final ViewHolder holder, final int position) {
        holder.Phone.setTag(this.Phones.get(holder.getAdapterPosition()).Tag);
        holder.Phone.setText(this.Phones.get(holder.getAdapterPosition()).Phone);
        holder.Phone.setHint(this.Phones.get(holder.getAdapterPosition()).Name);

        holder.Name.setText(this.Phones.get(holder.getAdapterPosition()).Name);

        holder.Call.setTag(this.Phones.get(holder.getAdapterPosition()).Tag);
        holder.Call.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                String uri = "tel:" + Phones.get(holder.getAdapterPosition()).Phone.trim() ;
                Intent intent = new Intent(Intent.ACTION_DIAL);
                intent.setData(Uri.parse(uri));
                Context.startActivity(intent);
            }
        });
    }

    @Override
    public int getItemCount() {
        return this.Phones.size();
    }

    public Phone getItem(int position) {
        return this.Phones.get(position);
    }

    public void setClickListener(ItemClickListener itemClickListener) {
        this.mClickListener = itemClickListener;
    }

    public interface ItemClickListener {
        void onItemClick(View view, int position);
    }

    public class ViewHolder extends RecyclerView.ViewHolder implements View.OnClickListener {
        ImageView Call;
        EditText Phone;
        TextView Name;

        public ViewHolder(View itemView) {
            super(itemView);
            this.Call= itemView.findViewById(R.id.rv_phones_btn);
            this.Phone= itemView.findViewById(R.id.rv_phones_phone);
            this.Name= itemView.findViewById(R.id.rv_phones_txt);
            itemView.setOnClickListener(this);
        }

        @Override
        public void onClick(View view) {
            if (mClickListener != null) mClickListener.onItemClick(view, getAdapterPosition());
        }
    }
}
