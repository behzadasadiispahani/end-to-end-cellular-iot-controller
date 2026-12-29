package com.isfbehzad.hooshyar.obj;

import java.util.List;

/**
 * Created by Behzad on 21/05/2020.
 */

public class Time {
    public int ID;
    public Object Tag;
    public int Start;
    public int Finish;

    /**
     * @param ID
     * @param start in seconds
     * @param finish in seconds
     */
    public Time(int ID, int start, int finish) {
        this.ID = ID;
        this.Tag = String.format("%s %d", "TIMES:", ID);
        this.Start = start;
        this.Finish = finish;
    }
}
