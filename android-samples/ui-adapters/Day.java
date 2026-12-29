package com.isfbehzad.hooshyar.obj;

import com.isfbehzad.hooshyar.db.ProgMonth;

import java.util.List;

/**
 * Created by Behzad on 21/05/2020.
 */

public class Day {
    public int ID;
    public int IdHooshyar;
    public int IdIO;
    public Object Tag;
    public List<ProgMonth> ProgMonth;
    public String Title;
    public int Count;

    public Day(int ID,int idHooshyar,int idIO, String title, List<ProgMonth> progMonth) {
        this.ID = ID;
        this.IdHooshyar = idHooshyar;
        this.IdIO = idIO;
        this.Tag = String.format("%s %d", "DAYS:", ID);
        this.Title = title;
        this.ProgMonth= progMonth;
        this.Count = 0;
        if (progMonth!= null) {
            this.Count = progMonth.size();
        }
    }
}
