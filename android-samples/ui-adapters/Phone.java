package com.isfbehzad.hooshyar.obj;

/**
 * Created by Behzad on 21/05/2020.
 */

public class Phone {
    public int ID;
    public Object Tag;
    public String Phone;
    public String Name;

    public Phone(int ID, String name,String phone) {
        this.ID = ID;
        this.Tag = String.format("%s %d", "PHONE:", ID);
        this.Phone = phone;
        this.Name= name;
    }
}
