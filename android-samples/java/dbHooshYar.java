package com.isfbehzad.hooshyar.db;

import android.content.ContentValues;
import android.database.Cursor;
import android.provider.BaseColumns;

import com.isfbehzad.hooshyar.process.References;


public class HooshYar {
    //region Members
    public int IdPlace;
    public long SyncedIdPlace;
    public int FlagIdPlace;
    public int Id;
    public boolean Enable;
    public String Name;
    public String SerialNumber;
    public long SyncedName;
    public int FlagName;

    ////////////////////////////////////
    public boolean ServerHwEnable;
    public String ServerHwUrl;
    public int ServerHwPort;
    public int ServerHwIntervalSendData;
    public int ServerHwIntervalSendLive;
    public long SyncedServerHw;
    public int FlagServerHw;
    ////////////////////////////////////
    public boolean ServerAndroidEnable;
    public String ServerAndroidUrl;
    public int ServerAndroidPort;
    public int ServerAndroidIntervalSendData;
    public int ServerAndroidIntervalSendLive;
    public long SyncedServerAndroid;
    public int FlagServerAndroid;
    ////////////////////////////////////
    public boolean ServerNtpEnable;
    public String ServerNtpUrl;
    public int ServerNtpPort;
    public int ServerNtpIntervalSendData;
    public int ServerNtpIntervalSendLive;
    public float ServerNtpTimezone;
    public long SyncedServerNtp;
    public int FlagServerNtp;
    ////////////////////////////////////
    public boolean GpsEnable;
    public int GpsIntervalRefresh;
    public long SyncedGps;
    public int FlagGps;
    ////////////////////////////////////
    public boolean SmsEnable;
    public int SmsIntervalSendData;
    public long SyncedSms;
    public int FlagSms;
    ////////////////////////////////////
    public boolean WiFiEnable;
    public int WiFiInterval;
    public String WiFiSerial;
    public String WiFiSSID;
    public String WiFiPASS;
    public long SyncedWiFi;
    public int FlagWifi;
    ////////////////////////////////////
    public boolean BluetoothEnable;
    public String BluetoothSerial;
    public String BluetoothHost;
    public String BluetoothPass;
    public int BluetoothIntervalRefresh;
    public long SyncedBluetooth;
    public int FlagBluetooth;
    ////////////////////////////////////
    public int InstallStatus;
    public long InstallTime;
    public long SyncedInstall;
    public int FlagInstall;
    ////////////////////////////////////
    public String SimcardNumber;
    public long SyncedSimcardNumer;
    public int FlagSimcardNumber;
    public long SyncedIO;
    public int FlagIO;
    public long IsSynced;
    public boolean FlagIsSynced;
    ////////////////////////////////////
    //endregion Members

    //region Constructor
    public HooshYar()
    {}
    public HooshYar(int idPlace,long syncedIdPlace,int flagIdPlace,
                    int id, boolean enable,String serialNumber,
                    String name, long syncedName,int flagName,
                    boolean serverHwEnable, String serverHwUrl, int serverHwPort, int serverHwIntervalSendData,
                    int serverHwIntervalSendLive, long syncedServerHw,int flagServerHw,
                    boolean serverAndroidEnable, String serverAndroidUrl, int serverAndroidPort, int serverAndroidIntervalSendData,
                    int serverAndroidIntervalSendLive, long syncedServerAndroid,int flagServerAndroid,
                    boolean serverNtpEnable, String serverNtpUrl, int serverNtpPort, int serverNtpIntervalSendData,
                    int serverNtpIntervalSendLive, float serverNtpTimezone, long syncedServerNtp,int flagServerNtp,
                    boolean gpsEnable, int gpsIntervalRefresh,long syncedGps, int flagGps,
                    boolean smsEnable, int smsIntervalSendData, long syncedSms,int flagSms,
                    boolean wiFiEnable, int wiFiInterval,String wiFiSerial, String wiFiSSID, String wiFiPASS, long syncedWiFi,int flagWifi,
                    boolean bluetoothEnable,String bluetoothSerial,String bluetoothHost,String bluetoothPass,
                    int bluetoothIntervalRefresh, long syncedBluetooth,int flagBluetooth,
                    int installStatus, long installTime, long syncedInstall,int flagInstall,
                    String simcardNumber, long syncedSimcardNumer,int flagSimcardNumber,
                    long syncedIO,int flagIO,
                    long isSynced,boolean flagIsSynced) {
        this.IdPlace = idPlace;
        this.SyncedIdPlace = syncedIdPlace;
        this.FlagIdPlace = flagIdPlace;
        this.Id = id;
        this.Enable = enable;
        this.SerialNumber= serialNumber;
        this.Name = name;
        this.SyncedName = syncedName;
        this.FlagName = flagName;
        this.ServerHwEnable = serverHwEnable;
        this.ServerHwUrl = serverHwUrl;
        this.ServerHwPort = serverHwPort;
        this.ServerHwIntervalSendData = serverHwIntervalSendData;
        this.ServerHwIntervalSendLive = serverHwIntervalSendLive;
        this.SyncedServerHw = syncedServerHw;
        this.FlagServerHw = flagServerHw;
        this.ServerAndroidEnable = serverAndroidEnable;
        this.ServerAndroidUrl = serverAndroidUrl;
        this.ServerAndroidPort = serverAndroidPort;
        this.ServerAndroidIntervalSendData = serverAndroidIntervalSendData;
        this.ServerAndroidIntervalSendLive = serverAndroidIntervalSendLive;
        this.SyncedServerAndroid = syncedServerAndroid;
        this.FlagServerAndroid = flagServerAndroid;
        this.ServerNtpEnable = serverNtpEnable;
        this.ServerNtpUrl = serverNtpUrl;
        this.ServerNtpPort = serverNtpPort;
        this.ServerNtpIntervalSendData = serverNtpIntervalSendData;
        this.ServerNtpIntervalSendLive = serverNtpIntervalSendLive;
        this.ServerNtpTimezone = serverNtpTimezone;
        this.SyncedServerNtp = syncedServerNtp;
        this.FlagServerNtp = flagServerNtp;
        this.GpsEnable = gpsEnable;
        this.GpsIntervalRefresh = gpsIntervalRefresh;
        this.SyncedGps = syncedGps;
        this.FlagGps = flagGps;
        this.SmsEnable = smsEnable;
        this.SmsIntervalSendData = smsIntervalSendData;
        this.SyncedSms = syncedSms;
        this.FlagSms= flagSms;
        this.WiFiEnable = wiFiEnable;
        this.WiFiInterval = wiFiInterval;
        this.WiFiSerial= wiFiSerial;
        this.WiFiSSID = wiFiSSID;
        this.WiFiPASS = wiFiPASS;
        this.SyncedWiFi = syncedWiFi;
        this.FlagWifi = flagWifi;
        this.BluetoothEnable = bluetoothEnable;
        this.BluetoothSerial = bluetoothSerial;
        this.BluetoothHost = bluetoothHost;
        this.BluetoothPass = bluetoothPass;
        this.BluetoothIntervalRefresh = bluetoothIntervalRefresh;
        this.SyncedBluetooth = syncedBluetooth;
        this.FlagBluetooth= flagBluetooth;
        this.InstallStatus = installStatus;
        this.InstallTime = installTime;
        this.SyncedInstall = syncedInstall;
        this.FlagInstall = flagInstall;
        this.SimcardNumber = simcardNumber;
        this.SyncedSimcardNumer = syncedSimcardNumer;
        this.FlagSimcardNumber = flagSimcardNumber;
        this.SyncedIO = syncedIO;
        this.FlagIO = flagIO;
        this.IsSynced= isSynced;
        this.FlagIsSynced = flagIsSynced;
    }
    //endregion Constructor
    /////////////////////////////////////Database Func//////////////////////////////
    //region Create Table
    public static final String SQL_CREATE_ENTRIES =
            "CREATE TABLE IF NOT EXISTS " + HooshYarEntry.TABLE_NAME + " ( " +
                    HooshYarEntry._ID + " INTEGER UNIQUE PRIMARY KEY, " +
                    HooshYarEntry.COLUMN_ID_PLACE + " INTEGER , " +
                    HooshYarEntry.COLUMN_IS_SYNCED_ID_PLACE + " INTEGER, " +
                    HooshYarEntry.COLUMN_IS_FLAG_ID_PLACE + " INTEGER, " +
                    HooshYarEntry.COLUMN_ENABLE + " INTEGER , " +
                    HooshYarEntry.COLUMN_NAME + " TEXT UNIQUE, " +
                    HooshYarEntry.COLUMN_SERIAL_NUMBER + " TEXT UNIQUE, " +
                    HooshYarEntry.COLUMN_IS_SYNCED_NAME + " INTEGER, " +
                    HooshYarEntry.COLUMN_IS_FLAG_NAME + " INTEGER, " +
                    ////////////////////////////////////////
                    HooshYarEntry.COLUMN_SERVER_HW_ENABLE + " INTEGER, " +
                    HooshYarEntry.COLUMN_SERVER_HW_URL + " TEXT, " +
                    HooshYarEntry.COLUMN_SERVER_HW_PORT + " INTEGER, " +
                    HooshYarEntry.COLUMN_SERVER_HW_INTERVAL_DATA + " INTEGER, " +
                    HooshYarEntry.COLUMN_SERVER_HW_INTERVAL_LIVE + " INTEGER, " +
                    HooshYarEntry.COLUMN_IS_SYNCED_SERVER_HW + " INTEGER, " +
                    HooshYarEntry.COLUMN_IS_FLAG_SERVER_HW + " INTEGER, " +
                    ////////////////////////////////////////
                    HooshYarEntry.COLUMN_SERVER_ANDROID_ENABLE + " INTEGER, " +
                    HooshYarEntry.COLUMN_SERVER_ANDROID_URL + " TEXT, " +
                    HooshYarEntry.COLUMN_SERVER_ANDROID_PORT + " INTEGER, " +
                    HooshYarEntry.COLUMN_SERVER_ANDROID_INTERVAL_DATA + " INTEGER, " +
                    HooshYarEntry.COLUMN_SERVER_ANDROID_INTERVAL_LIVE + " INTEGER, " +
                    HooshYarEntry.COLUMN_IS_SYNCED_SERVER_ANDROID + " INTEGER, " +
                    HooshYarEntry.COLUMN_IS_FLAG_SERVER_ANDROID + " INTEGER, " +
                    ////////////////////////////////////////
                    HooshYarEntry.COLUMN_SERVER_NTP_ENABLE + " INTEGER, " +
                    HooshYarEntry.COLUMN_SERVER_NTP_URL + " TEXT, " +
                    HooshYarEntry.COLUMN_SERVER_NTP_PORT + " INTEGER, " +
                    HooshYarEntry.COLUMN_SERVER_NTP_INTERVAL_DATA + " INTEGER, " +
                    HooshYarEntry.COLUMN_SERVER_NTP_INTERVAL_LIVE + " INTEGER, " +
                    HooshYarEntry.COLUMN_SERVER_NTP_TIME_ZONE + " REAL, " +
                    HooshYarEntry.COLUMN_IS_SYNCED_SERVER_NTP + " INTEGER, " +
                    HooshYarEntry.COLUMN_IS_FLAG_SERVER_NTP + " INTEGER, " +
                    ////////////////////////////////////////
                    HooshYarEntry.COLUMN_GPS_ENABLE + " INTEGER, " +
                    HooshYarEntry.COLUMN_GPS_INTERVAL_REFRESH + " INTEGER, " +
                    HooshYarEntry.COLUMN_IS_SYNCED_GPS + " INTEGER,  " +
                    HooshYarEntry.COLUMN_IS_FLAG_GPS + " INTEGER,  " +
                    ////////////////////////////////////////
                    HooshYarEntry.COLUMN_SMS_ENABLE + " INTEGER, " +
                    HooshYarEntry.COLUMN_SMS_INTERVAL_DATA + " INTEGER, " +
                    HooshYarEntry.COLUMN_IS_SYNCED_SMS + " INTEGER, " +
                    HooshYarEntry.COLUMN_IS_FLAG_SMS + " INTEGER, " +
                    ////////////////////////////////////////
                    HooshYarEntry.COLUMN_WIFI_ENABLE + " INTEGER, " +
                    HooshYarEntry.COLUMN_WIFI_SERIAL + " TEXT, " +
                    HooshYarEntry.COLUMN_WIFI_SSID + " TEXT, " +
                    HooshYarEntry.COLUMN_WIFI_PASS + " TEXT, " +
                    HooshYarEntry.COLUMN_WIFI_INTERVAL_DATA + " INTEGER, " +
                    HooshYarEntry.COLUMN_IS_SYNCED_WIFI + " INTEGER, " +
                    HooshYarEntry.COLUMN_IS_FLAG_WIFI + " INTEGER, " +
                    ////////////////////////////////////////
                    HooshYarEntry.COLUMN_BLUETOOTH_ENABLE + " INTEGER, " +
                    HooshYarEntry.COLUMN_BLUETOOTH_SERIAL+ " TEXT, " +
                    HooshYarEntry.COLUMN_BLUETOOTH_HOST+ " TEXT, " +
                    HooshYarEntry.COLUMN_BLUETOOTH_PASS+ " TEXT, " +
                    HooshYarEntry.COLUMN_BLUETOOTH_INTERVAL_DATA + " INTEGER, " +
                    HooshYarEntry.COLUMN_IS_SYNCED_BLUETOOTH + " INTEGER, " +
                    HooshYarEntry.COLUMN_IS_FLAG_BLUETOOTH + " INTEGER, " +
                    ////////////////////////////////////////
                    HooshYarEntry.COLUMN_INSTALL_STATUS + " INTEGER, " +
                    HooshYarEntry.COLUMN_INSTALL_TIME + " INTEGER, " +
                    HooshYarEntry.COLUMN_IS_SYNCED_INSTALL + " INTEGER, " +
                    HooshYarEntry.COLUMN_IS_FLAG_INSTALL + " INTEGER, " +
                    ////////////////////////////////////////
                    HooshYarEntry.COLUMN_SIMCARD_NUMBER + " TEXT, " +
                    HooshYarEntry.COLUMN_IS_SYNCED + " INTEGER, " +
                    HooshYarEntry.COLUMN_IS_FLAG_SYNCED + " INTEGER, " +
                    HooshYarEntry.COLUMN_IS_SYNCED_IO + " INTEGER, " +
                    HooshYarEntry.COLUMN_IS_FLAG_IO + " INTEGER, " +
                    HooshYarEntry.COLUMN_IS_SYNCED_SIMCARD_NUMBER + " INTEGER, " +
                    HooshYarEntry.COLUMN_IS_FLAG_SIMCARD_NUMBER + " INTEGER " +
                    ")";
    //endregion Create Table
    public static final String SQL_DELETE_ENTRIES =
            "DROP TABLE IF EXISTS " + HooshYarEntry.TABLE_NAME;

    //////////////////////////////////////
    public static int delete(String name) {
        String selection = HooshYarEntry.COLUMN_NAME + " = ? ";
        String[] selectionArgs = {name};
        return DbHelper.writableDatabase.delete(HooshYarEntry.TABLE_NAME, selection, selectionArgs);
    }
    //////////////////////////////////////
    public static long insert(String name,String serial,String btSerial,String wifiSerial, boolean enable, int idPlace) throws Exception {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_ID_PLACE, idPlace);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_ID_PLACE, System.currentTimeMillis());
        values.put(HooshYarEntry.COLUMN_IS_FLAG_ID_PLACE, DeviceDefinitions.SYNCHRONIZE_DEVICE_ANDROID);
        values.put(HooshYarEntry.COLUMN_NAME, name);
        values.put(HooshYarEntry.COLUMN_SERIAL_NUMBER, serial);
        values.put(HooshYarEntry.COLUMN_BLUETOOTH_SERIAL, btSerial);
        values.put(HooshYarEntry.COLUMN_WIFI_SERIAL, wifiSerial);
        values.put(HooshYarEntry.COLUMN_ENABLE, enable ? 1 : 0);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_NAME, System.currentTimeMillis());
        values.put(HooshYarEntry.COLUMN_IS_FLAG_NAME, DeviceDefinitions.SYNCHRONIZE_DEVICE_ANDROID);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_SERVER_HW, System.currentTimeMillis());
        values.put(HooshYarEntry.COLUMN_IS_FLAG_SERVER_HW, DeviceDefinitions.SYNCHRONIZE_DEVICE_ANDROID);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_SERVER_NTP, System.currentTimeMillis());
        values.put(HooshYarEntry.COLUMN_IS_FLAG_SERVER_NTP, DeviceDefinitions.SYNCHRONIZE_DEVICE_ANDROID);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_GPS, System.currentTimeMillis());
        values.put(HooshYarEntry.COLUMN_IS_FLAG_GPS, DeviceDefinitions.SYNCHRONIZE_DEVICE_ANDROID);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_SMS, System.currentTimeMillis());
        values.put(HooshYarEntry.COLUMN_IS_FLAG_SMS, DeviceDefinitions.SYNCHRONIZE_DEVICE_ANDROID);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_WIFI, System.currentTimeMillis());
        values.put(HooshYarEntry.COLUMN_IS_FLAG_WIFI, DeviceDefinitions.SYNCHRONIZE_DEVICE_ANDROID);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_BLUETOOTH, System.currentTimeMillis());
        values.put(HooshYarEntry.COLUMN_IS_FLAG_BLUETOOTH, DeviceDefinitions.SYNCHRONIZE_DEVICE_ANDROID);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_INSTALL, System.currentTimeMillis());
        values.put(HooshYarEntry.COLUMN_IS_FLAG_INSTALL, DeviceDefinitions.SYNCHRONIZE_DEVICE_ANDROID);
        values.put(HooshYarEntry.COLUMN_IS_FLAG_SIMCARD_NUMBER, System.currentTimeMillis());
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_SIMCARD_NUMBER, DeviceDefinitions.SYNCHRONIZE_DEVICE_ANDROID);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_IO, System.currentTimeMillis());
        values.put(HooshYarEntry.COLUMN_IS_FLAG_IO, DeviceDefinitions.SYNCHRONIZE_DEVICE_ANDROID);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED, System.currentTimeMillis());
        values.put(HooshYarEntry.COLUMN_IS_FLAG_SYNCED, false);//false
        // Insert the new row, returning the primary key value of the new row
        return DbHelper.writableDatabase.insert(HooshYarEntry.TABLE_NAME, null, values);
    }
    //////////////////////////////////////
    public static long insert(HooshYar hooshYar) throws Exception {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_ID_PLACE, hooshYar.IdPlace);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_ID_PLACE, System.currentTimeMillis());
        values.put(HooshYarEntry.COLUMN_IS_FLAG_ID_PLACE, DeviceDefinitions.SYNCHRONIZE_DEVICE_ANDROID);
        values.put(HooshYarEntry.COLUMN_NAME, hooshYar.Name);
        values.put(HooshYarEntry.COLUMN_SERIAL_NUMBER, hooshYar.SerialNumber);
        values.put(HooshYarEntry.COLUMN_ENABLE, hooshYar.Enable);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_NAME, System.currentTimeMillis());
        values.put(HooshYarEntry.COLUMN_IS_FLAG_NAME, DeviceDefinitions.SYNCHRONIZE_DEVICE_ANDROID);
        ///////////////////////////////////////////////////////////////////////////
        values.put(HooshYarEntry.COLUMN_SERVER_HW_ENABLE, hooshYar.ServerHwEnable);
        values.put(HooshYarEntry.COLUMN_SERVER_HW_URL, hooshYar.ServerHwUrl);
        values.put(HooshYarEntry.COLUMN_SERVER_HW_PORT, hooshYar.ServerHwPort);
        values.put(HooshYarEntry.COLUMN_SERVER_HW_INTERVAL_DATA, hooshYar.ServerHwIntervalSendData);
        values.put(HooshYarEntry.COLUMN_SERVER_HW_INTERVAL_LIVE, hooshYar.ServerHwIntervalSendLive);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_SERVER_HW, System.currentTimeMillis());
        values.put(HooshYarEntry.COLUMN_IS_FLAG_SERVER_HW, DeviceDefinitions.SYNCHRONIZE_DEVICE_ANDROID);
        ///////////////////////////////////////////////////////////////////////////
        values.put(HooshYarEntry.COLUMN_SERVER_ANDROID_ENABLE, hooshYar.ServerAndroidEnable);
        values.put(HooshYarEntry.COLUMN_SERVER_ANDROID_URL, hooshYar.ServerAndroidUrl);
        values.put(HooshYarEntry.COLUMN_SERVER_ANDROID_PORT, hooshYar.ServerAndroidPort);
        values.put(HooshYarEntry.COLUMN_SERVER_ANDROID_INTERVAL_DATA, hooshYar.ServerAndroidIntervalSendData);
        values.put(HooshYarEntry.COLUMN_SERVER_ANDROID_INTERVAL_LIVE, hooshYar.ServerAndroidIntervalSendLive);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_SERVER_ANDROID, System.currentTimeMillis());
        values.put(HooshYarEntry.COLUMN_IS_FLAG_SERVER_ANDROID, DeviceDefinitions.SYNCHRONIZE_DEVICE_ANDROID);
        ///////////////////////////////////////////////////////////////////////////
        values.put(HooshYarEntry.COLUMN_SERVER_NTP_ENABLE, hooshYar.ServerNtpEnable);
        values.put(HooshYarEntry.COLUMN_SERVER_NTP_URL, hooshYar.ServerNtpUrl);
        values.put(HooshYarEntry.COLUMN_SERVER_NTP_PORT, hooshYar.ServerNtpPort);
        values.put(HooshYarEntry.COLUMN_SERVER_NTP_INTERVAL_DATA, hooshYar.ServerNtpIntervalSendData);
        values.put(HooshYarEntry.COLUMN_SERVER_NTP_INTERVAL_LIVE, hooshYar.ServerNtpIntervalSendLive);
        values.put(HooshYarEntry.COLUMN_SERVER_NTP_TIME_ZONE, hooshYar.ServerNtpTimezone);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_SERVER_NTP, System.currentTimeMillis());
        values.put(HooshYarEntry.COLUMN_IS_FLAG_SERVER_NTP, DeviceDefinitions.SYNCHRONIZE_DEVICE_ANDROID);
        ///////////////////////////////////////////////////////////////////////////
        values.put(HooshYarEntry.COLUMN_GPS_ENABLE, hooshYar.GpsEnable);
        values.put(HooshYarEntry.COLUMN_GPS_INTERVAL_REFRESH, hooshYar.GpsIntervalRefresh);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_GPS, System.currentTimeMillis());
        values.put(HooshYarEntry.COLUMN_IS_FLAG_GPS, DeviceDefinitions.SYNCHRONIZE_DEVICE_ANDROID);
        ///////////////////////////////////////////////////////////////////////////
        values.put(HooshYarEntry.COLUMN_SMS_ENABLE, hooshYar.SmsEnable);
        values.put(HooshYarEntry.COLUMN_SMS_INTERVAL_DATA, hooshYar.SmsIntervalSendData);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_SMS, System.currentTimeMillis());
        values.put(HooshYarEntry.COLUMN_IS_FLAG_SMS, DeviceDefinitions.SYNCHRONIZE_DEVICE_ANDROID);
        ///////////////////////////////////////////////////////////////////////////
        values.put(HooshYarEntry.COLUMN_WIFI_ENABLE, hooshYar.WiFiEnable);
        values.put(HooshYarEntry.COLUMN_WIFI_INTERVAL_DATA, hooshYar.WiFiInterval);
        values.put(HooshYarEntry.COLUMN_WIFI_SERIAL, hooshYar.WiFiSerial);
        values.put(HooshYarEntry.COLUMN_WIFI_SSID, hooshYar.WiFiSSID);
        values.put(HooshYarEntry.COLUMN_WIFI_PASS, hooshYar.WiFiPASS);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_WIFI, System.currentTimeMillis());
        values.put(HooshYarEntry.COLUMN_IS_FLAG_WIFI, DeviceDefinitions.SYNCHRONIZE_DEVICE_ANDROID);
        ///////////////////////////////////////////////////////////////////////////
        values.put(HooshYarEntry.COLUMN_BLUETOOTH_ENABLE, hooshYar.BluetoothEnable);
        values.put(HooshYarEntry.COLUMN_BLUETOOTH_SERIAL, hooshYar.BluetoothSerial);
        values.put(HooshYarEntry.COLUMN_BLUETOOTH_HOST, hooshYar.BluetoothHost);
        values.put(HooshYarEntry.COLUMN_BLUETOOTH_PASS, hooshYar.BluetoothPass);
        values.put(HooshYarEntry.COLUMN_BLUETOOTH_INTERVAL_DATA, hooshYar.BluetoothIntervalRefresh);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_BLUETOOTH, System.currentTimeMillis());
        values.put(HooshYarEntry.COLUMN_IS_FLAG_BLUETOOTH, DeviceDefinitions.SYNCHRONIZE_DEVICE_ANDROID);
        ///////////////////////////////////////////////////////////////////////////
        values.put(HooshYarEntry.COLUMN_INSTALL_STATUS, hooshYar.InstallStatus);
        values.put(HooshYarEntry.COLUMN_INSTALL_TIME, hooshYar.InstallTime);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_INSTALL, System.currentTimeMillis());
        values.put(HooshYarEntry.COLUMN_IS_FLAG_INSTALL, DeviceDefinitions.SYNCHRONIZE_DEVICE_ANDROID);
        ///////////////////////////////////////////////////////////////////////////
        values.put(HooshYarEntry.COLUMN_SIMCARD_NUMBER, hooshYar.SimcardNumber);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_SIMCARD_NUMBER, System.currentTimeMillis());
        values.put(HooshYarEntry.COLUMN_IS_FLAG_SIMCARD_NUMBER, DeviceDefinitions.SYNCHRONIZE_DEVICE_ANDROID);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_IO, System.currentTimeMillis());
        values.put(HooshYarEntry.COLUMN_IS_FLAG_IO, DeviceDefinitions.SYNCHRONIZE_DEVICE_ANDROID);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED, System.currentTimeMillis());
        values.put(HooshYarEntry.COLUMN_IS_FLAG_SYNCED, DeviceDefinitions.SYNCHRONIZE_DEVICE_ANDROID);
        ///////////////////////////////////////////////////////////////////////////
        return DbHelper.writableDatabase.insert(HooshYarEntry.TABLE_NAME, null, values);
    }
    //////////////////////////////////////
    public static int updateName(String name,String newName, boolean enable,long syncTime,int syncFlag) {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_NAME, newName);
        values.put(HooshYarEntry.COLUMN_ENABLE, enable);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_NAME, syncTime);
        values.put(HooshYarEntry.COLUMN_IS_FLAG_NAME, syncFlag);
        ////////////////
        String selection = HooshYarEntry.COLUMN_NAME + " = ? ";
        String[] selectionArgs = {name};
        return DbHelper.writableDatabase.update(HooshYarEntry.TABLE_NAME, values, selection, selectionArgs);
    }
    //////////////////////////////////////
    public static int updateServerHw(int id, boolean enable, String url,int port , int intervalData, int intervalLive,long syncTime,int syncFlag) {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_SERVER_HW_ENABLE, enable);
        values.put(HooshYarEntry.COLUMN_SERVER_HW_URL,url);
        values.put(HooshYarEntry.COLUMN_SERVER_HW_PORT,port);
        values.put(HooshYarEntry.COLUMN_SERVER_HW_INTERVAL_DATA,intervalData);
        values.put(HooshYarEntry.COLUMN_SERVER_HW_INTERVAL_LIVE,intervalLive);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_SERVER_HW, syncTime);
        values.put(HooshYarEntry.COLUMN_IS_FLAG_SERVER_HW, syncFlag);
        ////////////////
        String selection = HooshYarEntry._ID + " = ? ";
        String[] selectionArgs = {Integer.toString(id)};
        return DbHelper.writableDatabase.update(HooshYarEntry.TABLE_NAME, values, selection, selectionArgs);
    }
    //////////////////////////////////////
    public static int updateServerAndroid(int id, boolean enable, String url,int port , int intervalData, int intervalLive,long syncTime,int syncFlag) {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_SERVER_ANDROID_ENABLE, enable);
        values.put(HooshYarEntry.COLUMN_SERVER_ANDROID_URL,url);
        values.put(HooshYarEntry.COLUMN_SERVER_ANDROID_PORT,port);
        values.put(HooshYarEntry.COLUMN_SERVER_ANDROID_INTERVAL_DATA,intervalData);
        values.put(HooshYarEntry.COLUMN_SERVER_ANDROID_INTERVAL_LIVE,intervalLive);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_SERVER_ANDROID, syncTime);
        values.put(HooshYarEntry.COLUMN_IS_FLAG_SERVER_ANDROID, syncFlag);
        ////////////////
        String selection = HooshYarEntry._ID + " = ? ";
        String[] selectionArgs = {Integer.toString(id)};
        return DbHelper.writableDatabase.update(HooshYarEntry.TABLE_NAME, values, selection, selectionArgs);
    }
    //////////////////////////////////////
    public static int updateServerNtp(int id, boolean enable, String url,int port , int intervalData, int intervalLive,float timezone,long syncTime,int syncFlag) {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_SERVER_NTP_ENABLE, enable);
        values.put(HooshYarEntry.COLUMN_SERVER_NTP_URL,url);
        values.put(HooshYarEntry.COLUMN_SERVER_NTP_PORT,port);
        values.put(HooshYarEntry.COLUMN_SERVER_NTP_INTERVAL_DATA,intervalData);
        values.put(HooshYarEntry.COLUMN_SERVER_NTP_INTERVAL_LIVE,intervalLive);
        values.put(HooshYarEntry.COLUMN_SERVER_NTP_TIME_ZONE,timezone);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_SERVER_NTP, syncTime);
        values.put(HooshYarEntry.COLUMN_IS_FLAG_SERVER_NTP, syncFlag);
        ////////////////
        String selection = HooshYarEntry._ID + " = ? ";
        String[] selectionArgs = {Integer.toString(id)};
        return DbHelper.writableDatabase.update(HooshYarEntry.TABLE_NAME, values, selection, selectionArgs);
    }
    //////////////////////////////////////
    public static int updateGps(int id, boolean enable, int intervalData,long syncTime,int syncFlag) {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_GPS_ENABLE, enable);
        values.put(HooshYarEntry.COLUMN_GPS_INTERVAL_REFRESH,intervalData);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_GPS, syncTime);
        values.put(HooshYarEntry.COLUMN_IS_FLAG_GPS, syncFlag);
        ////////////////
        String selection = HooshYarEntry._ID+ " = ? ";
        String[] selectionArgs = {Integer.toString(id)};
        return DbHelper.writableDatabase.update(HooshYarEntry.TABLE_NAME, values, selection, selectionArgs);
    }
    //////////////////////////////////////
    public static int updateSms(int id, boolean enable, int intervalData,long syncTime,int syncFlag) {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_SMS_ENABLE, enable);
        values.put(HooshYarEntry.COLUMN_SMS_INTERVAL_DATA,intervalData);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_SMS, syncTime);
        values.put(HooshYarEntry.COLUMN_IS_FLAG_SMS, syncFlag);
        ////////////////
        String selection = HooshYarEntry._ID+ " = ? ";
        String[] selectionArgs = {Integer.toString(id)};
        return DbHelper.writableDatabase.update(HooshYarEntry.TABLE_NAME, values, selection, selectionArgs);
    }
    //////////////////////////////////////
    public static int updateWiFi(int id, boolean enable, int intervalData,String wiFiSerial,String wiFiSSID,String wiFiPASS,long syncTime,int syncFlag) {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_WIFI_ENABLE, enable);
        values.put(HooshYarEntry.COLUMN_WIFI_INTERVAL_DATA,intervalData);
        values.put(HooshYarEntry.COLUMN_WIFI_SERIAL,wiFiSerial);
        values.put(HooshYarEntry.COLUMN_WIFI_SSID,wiFiSSID);
        values.put(HooshYarEntry.COLUMN_WIFI_PASS,wiFiPASS);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_WIFI, syncTime);
        values.put(HooshYarEntry.COLUMN_IS_FLAG_WIFI, syncFlag);
        ////////////////
        String selection = HooshYarEntry._ID+ " = ? ";
        String[] selectionArgs = {Integer.toString(id)};
        return DbHelper.writableDatabase.update(HooshYarEntry.TABLE_NAME, values, selection, selectionArgs);
    }
    //////////////////////////////////////
    public static int updateBluetooth(int id, boolean enable, int intervalData,String bluetoothSerial,String bluetoothHost,
                                      String bluetoothPass,long syncTime,int syncFlag) {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_BLUETOOTH_ENABLE, enable);
        values.put(HooshYarEntry.COLUMN_BLUETOOTH_SERIAL,bluetoothSerial);
        values.put(HooshYarEntry.COLUMN_BLUETOOTH_HOST, bluetoothHost);
        values.put(HooshYarEntry.COLUMN_BLUETOOTH_PASS, bluetoothPass);
        values.put(HooshYarEntry.COLUMN_BLUETOOTH_INTERVAL_DATA,intervalData);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_BLUETOOTH, syncTime);
        values.put(HooshYarEntry.COLUMN_IS_FLAG_BLUETOOTH, syncFlag);
        ////////////////
        String selection = HooshYarEntry._ID+ " = ? ";
        String[] selectionArgs = {Integer.toString(id)};
        return DbHelper.writableDatabase.update(HooshYarEntry.TABLE_NAME, values, selection, selectionArgs);
    }
    //////////////////////////////////////
    public static int updateInstall(int id, int status, long installTime,long syncTime,int syncFlag) {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_INSTALL_STATUS, status);
        values.put(HooshYarEntry.COLUMN_INSTALL_TIME,installTime);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_INSTALL, syncTime);
        values.put(HooshYarEntry.COLUMN_IS_FLAG_INSTALL, syncFlag);
        ////////////////
        String selection = HooshYarEntry._ID+ " = ? ";
        String[] selectionArgs = {Integer.toString(id)};
        return DbHelper.writableDatabase.update(HooshYarEntry.TABLE_NAME, values, selection, selectionArgs);
    }
    //////////////////////////////////////
    public static int updateSimcardNumber(String name, String simcardNumber, long syncTime,int syncFlag) {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_SIMCARD_NUMBER,simcardNumber);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_SIMCARD_NUMBER, syncTime);
        values.put(HooshYarEntry.COLUMN_IS_FLAG_SIMCARD_NUMBER, syncFlag);
        ////////////////
        String selection = HooshYarEntry.COLUMN_NAME + " = ? ";
        String[] selectionArgs = {name};
        return DbHelper.writableDatabase.update(HooshYarEntry.TABLE_NAME, values, selection, selectionArgs);
    }
    //////////////////////////////////////
    public static int updateSimcardNumber(int id, String simcardNumber,long syncTime,int syncFlag) {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_SIMCARD_NUMBER,simcardNumber);
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_SIMCARD_NUMBER, syncTime);
        values.put(HooshYarEntry.COLUMN_IS_FLAG_SIMCARD_NUMBER, syncFlag);
        ////////////////
        String selection = HooshYarEntry._ID+ " = ? ";
        String[] selectionArgs = {Integer.toString(id)};
        return DbHelper.writableDatabase.update(HooshYarEntry.TABLE_NAME, values, selection, selectionArgs);
    }
    //////////////////////////////////////
    public static int updateSynced(int id,long syncTime,boolean isSynced) {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_IS_SYNCED, syncTime);
        values.put(HooshYarEntry.COLUMN_IS_FLAG_SYNCED, isSynced);
        ////////////////
        String selection = HooshYarEntry._ID + " = ? ";
        String[] selectionArgs = {Integer.toString(id)};
        return DbHelper.writableDatabase.update(HooshYarEntry.TABLE_NAME, values, selection, selectionArgs);
    }
    //////////////////////////////////////
    public static int updateSyncedIO(String name,long syncTime,int syncFlag) {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_IO, syncTime);
        values.put(HooshYarEntry.COLUMN_IS_FLAG_IO, syncFlag);
        ////////////////
        String selection = HooshYarEntry.COLUMN_NAME + " = ? ";
        String[] selectionArgs = {name};
        return DbHelper.writableDatabase.update(HooshYarEntry.TABLE_NAME, values, selection, selectionArgs);
    }
    //////////////////////////////////////
    public static int updateSyncedIdPlace(String name,long synced,int syncFlag) {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_ID_PLACE, synced);
        values.put(HooshYarEntry.COLUMN_IS_FLAG_ID_PLACE, syncFlag);
        ////////////////
        String selection = HooshYarEntry.COLUMN_NAME + " = ? ";
        String[] selectionArgs = {name};
        return DbHelper.writableDatabase.update(HooshYarEntry.TABLE_NAME, values, selection, selectionArgs);
    }
    //////////////////////////////////////
    public static int updateSyncedName(String name,long syncTime,int syncFlag) {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_NAME, syncTime);
        values.put(HooshYarEntry.COLUMN_IS_FLAG_NAME, syncFlag);
        ////////////////
        String selection = HooshYarEntry.COLUMN_NAME + " = ? ";
        String[] selectionArgs = {name};
        return DbHelper.writableDatabase.update(HooshYarEntry.TABLE_NAME, values, selection, selectionArgs);
    }
    //////////////////////////////////////
    public static int updateSyncedServerHw(String name,long syncTime,int syncFlag) {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_SERVER_HW, syncTime);
        values.put(HooshYarEntry.COLUMN_IS_FLAG_SERVER_HW, syncFlag);
        ////////////////
        String selection = HooshYarEntry.COLUMN_NAME + " = ? ";
        String[] selectionArgs = {name};
        return DbHelper.writableDatabase.update(HooshYarEntry.TABLE_NAME, values, selection, selectionArgs);
    }
    //////////////////////////////////////
    public static int updateSyncedServerAndroid(String name,long syncTime,int syncFlag) {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_SERVER_ANDROID, syncTime);
        values.put(HooshYarEntry.COLUMN_IS_FLAG_SERVER_ANDROID, syncFlag);
        ////////////////
        String selection = HooshYarEntry.COLUMN_NAME + " = ? ";
        String[] selectionArgs = {name};
        return DbHelper.writableDatabase.update(HooshYarEntry.TABLE_NAME, values, selection, selectionArgs);
    }
    //////////////////////////////////////
    public static int updateSyncedServerNtp(String name,long syncTime,int syncFlag) {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_SERVER_NTP, syncTime);
        values.put(HooshYarEntry.COLUMN_IS_FLAG_SERVER_NTP, syncFlag);
        ////////////////
        String selection = HooshYarEntry.COLUMN_NAME + " = ? ";
        String[] selectionArgs = {name};
        return DbHelper.writableDatabase.update(HooshYarEntry.TABLE_NAME, values, selection, selectionArgs);
    }
    //////////////////////////////////////
    public static int updateSyncedGps(String name,long syncTime,int syncFlag) {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_GPS, syncTime);
        values.put(HooshYarEntry.COLUMN_IS_FLAG_GPS, syncFlag);
        ////////////////
        String selection = HooshYarEntry.COLUMN_NAME + " = ? ";
        String[] selectionArgs = {name};
        return DbHelper.writableDatabase.update(HooshYarEntry.TABLE_NAME, values, selection, selectionArgs);
    }
    //////////////////////////////////////
    public static int updateSyncedSms(String name,long syncTime,int syncFlag) {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_SMS, syncTime);
        values.put(HooshYarEntry.COLUMN_IS_FLAG_SMS, syncFlag);
        ////////////////
        String selection = HooshYarEntry.COLUMN_NAME + " = ? ";
        String[] selectionArgs = {name};
        return DbHelper.writableDatabase.update(HooshYarEntry.TABLE_NAME, values, selection, selectionArgs);
    }
    //////////////////////////////////////
    public static int updateSyncedWiFi(String name,long syncTime,int syncFlag) {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_WIFI, syncTime);
        values.put(HooshYarEntry.COLUMN_IS_FLAG_WIFI, syncFlag);
        ////////////////
        String selection = HooshYarEntry.COLUMN_NAME + " = ? ";
        String[] selectionArgs = {name};
        return DbHelper.writableDatabase.update(HooshYarEntry.TABLE_NAME, values, selection, selectionArgs);
    }
    //////////////////////////////////////
    public static int updateSyncedBluetooth(String name,long syncTime,int syncFlag) {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_BLUETOOTH, syncTime);
        values.put(HooshYarEntry.COLUMN_IS_FLAG_BLUETOOTH, syncFlag);
        ////////////////
        String selection = HooshYarEntry.COLUMN_NAME + " = ? ";
        String[] selectionArgs = {name};
        return DbHelper.writableDatabase.update(HooshYarEntry.TABLE_NAME, values, selection, selectionArgs);
    }
    //////////////////////////////////////
    public static int updateSyncedInstall(String name,long syncTime,int syncFlag) {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_INSTALL, syncTime);
        values.put(HooshYarEntry.COLUMN_IS_FLAG_INSTALL, syncFlag);
        ////////////////
        String selection = HooshYarEntry.COLUMN_NAME + " = ? ";
        String[] selectionArgs = {name};
        return DbHelper.writableDatabase.update(HooshYarEntry.TABLE_NAME, values, selection, selectionArgs);
    }
    //////////////////////////////////////
    public static int updateSyncedSimcardNumber(int id,long syncTime,int syncFlag) {
        ContentValues values = new ContentValues();
        values.put(HooshYarEntry.COLUMN_IS_SYNCED_SIMCARD_NUMBER, syncTime);
        values.put(HooshYarEntry.COLUMN_IS_FLAG_SIMCARD_NUMBER, syncFlag);
        ////////////////
        String selection = HooshYarEntry._ID + " = ? ";
        String[] selectionArgs = {Integer.toString(id)};
        return DbHelper.writableDatabase.update(HooshYarEntry.TABLE_NAME, values, selection, selectionArgs);
    }

    public static HooshYar[] showAll() throws Exception {
        String[] projection = {
                HooshYarEntry.COLUMN_ID_PLACE,
                HooshYarEntry.COLUMN_IS_SYNCED_ID_PLACE,
                HooshYarEntry.COLUMN_IS_FLAG_ID_PLACE,
                HooshYarEntry._ID,
                HooshYarEntry.COLUMN_SERIAL_NUMBER,
                HooshYarEntry.COLUMN_NAME,
                HooshYarEntry.COLUMN_ENABLE,
                HooshYarEntry.COLUMN_IS_SYNCED_NAME,
                HooshYarEntry.COLUMN_IS_FLAG_NAME,
                /////////////////////////////////////////////
                HooshYarEntry.COLUMN_SERVER_HW_ENABLE,
                HooshYarEntry.COLUMN_SERVER_HW_URL,
                HooshYarEntry.COLUMN_SERVER_HW_PORT,
                HooshYarEntry.COLUMN_SERVER_HW_INTERVAL_DATA,
                HooshYarEntry.COLUMN_SERVER_HW_INTERVAL_LIVE,
                HooshYarEntry.COLUMN_IS_SYNCED_SERVER_HW,
                HooshYarEntry.COLUMN_IS_FLAG_SERVER_HW,
                /////////////////////////////////////////////
                HooshYarEntry.COLUMN_SERVER_ANDROID_ENABLE,
                HooshYarEntry.COLUMN_SERVER_ANDROID_URL,
                HooshYarEntry.COLUMN_SERVER_ANDROID_PORT,
                HooshYarEntry.COLUMN_SERVER_ANDROID_INTERVAL_DATA,
                HooshYarEntry.COLUMN_SERVER_ANDROID_INTERVAL_LIVE,
                HooshYarEntry.COLUMN_IS_SYNCED_SERVER_ANDROID,
                HooshYarEntry.COLUMN_IS_FLAG_SERVER_ANDROID,
                /////////////////////////////////////////////
                HooshYarEntry.COLUMN_SERVER_NTP_ENABLE,
                HooshYarEntry.COLUMN_SERVER_NTP_URL,
                HooshYarEntry.COLUMN_SERVER_NTP_PORT,
                HooshYarEntry.COLUMN_SERVER_NTP_INTERVAL_DATA,
                HooshYarEntry.COLUMN_SERVER_NTP_INTERVAL_LIVE,
                HooshYarEntry.COLUMN_SERVER_NTP_TIME_ZONE,
                HooshYarEntry.COLUMN_IS_SYNCED_SERVER_NTP,
                HooshYarEntry.COLUMN_IS_FLAG_SERVER_NTP,
                /////////////////////////////////////////////
                HooshYarEntry.COLUMN_GPS_ENABLE,
                HooshYarEntry.COLUMN_GPS_INTERVAL_REFRESH,
                HooshYarEntry.COLUMN_IS_SYNCED_GPS,
                HooshYarEntry.COLUMN_IS_FLAG_GPS,
                /////////////////////////////////////////////
                HooshYarEntry.COLUMN_SMS_ENABLE,
                HooshYarEntry.COLUMN_SMS_INTERVAL_DATA,
                HooshYarEntry.COLUMN_IS_SYNCED_SMS,
                HooshYarEntry.COLUMN_IS_FLAG_SMS,
                /////////////////////////////////////////////
                HooshYarEntry.COLUMN_WIFI_ENABLE,
                HooshYarEntry.COLUMN_WIFI_INTERVAL_DATA,
                HooshYarEntry.COLUMN_WIFI_SERIAL,
                HooshYarEntry.COLUMN_WIFI_SSID,
                HooshYarEntry.COLUMN_WIFI_PASS,
                HooshYarEntry.COLUMN_IS_SYNCED_WIFI,
                HooshYarEntry.COLUMN_IS_FLAG_WIFI,
                /////////////////////////////////////////////
                HooshYarEntry.COLUMN_BLUETOOTH_ENABLE,
                HooshYarEntry.COLUMN_BLUETOOTH_SERIAL,
                HooshYarEntry.COLUMN_BLUETOOTH_HOST,
                HooshYarEntry.COLUMN_BLUETOOTH_PASS,
                HooshYarEntry.COLUMN_BLUETOOTH_INTERVAL_DATA,
                HooshYarEntry.COLUMN_IS_SYNCED_BLUETOOTH,
                HooshYarEntry.COLUMN_IS_FLAG_BLUETOOTH,
                /////////////////////////////////////////////
                HooshYarEntry.COLUMN_INSTALL_STATUS,
                HooshYarEntry.COLUMN_INSTALL_TIME,
                HooshYarEntry.COLUMN_IS_SYNCED_INSTALL,
                HooshYarEntry.COLUMN_IS_FLAG_INSTALL,
                /////////////////////////////////////////////
                HooshYarEntry.COLUMN_SIMCARD_NUMBER,
                HooshYarEntry.COLUMN_IS_SYNCED_SIMCARD_NUMBER,
                HooshYarEntry.COLUMN_IS_FLAG_SIMCARD_NUMBER,
                HooshYarEntry.COLUMN_IS_SYNCED_IO,
                HooshYarEntry.COLUMN_IS_FLAG_IO,
                HooshYarEntry.COLUMN_IS_SYNCED,
                HooshYarEntry.COLUMN_IS_FLAG_SYNCED,
        };

        String sortOrder =
                HooshYarEntry._ID + " ASC LIMIT 20";//TODO: Handle limitation
        //String selection = DeviceEntry.COLUMN_IS_REGISTERED_UPDATE_FLAG + " = ? ";
        //String[] selectionArgs = {"1"};
        //////////////////////////////////////////////////////////
        Cursor cursor = DbHelper.readableDatabase.query(
                HooshYarEntry.TABLE_NAME,   // The table to query
                projection,             // The array of columns to return (pass null to get all)
                null,
                //      selection,                     // The columns for the WHERE clause
                null,
//                selectionArgs,                     // The values for the WHERE clause
                null,                   // don't group the rows
                null,                   // don't filter by row groups
                sortOrder               // The sort order
        );
        //////////////////////////////////////////////////////////
        if (cursor == null) {
            return null;
        }
        if(cursor.getCount() <= 0) {
            cursor.close();
            return null;
        }
        //////////////////////////////////////////////////////////
        cursor.moveToFirst();
        HooshYar[] places = new HooshYar[cursor.getCount()];

        //////////////////////////////////////////////////////////
        for (int i = 0; i < places.length; i++) {
            places[i] = new HooshYar(
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_ID_PLACE)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED_ID_PLACE)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_ID_PLACE)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry._ID)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_ENABLE)) == 1,
                    cursor.getString(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERIAL_NUMBER)),
                    cursor.getString(cursor.getColumnIndex(HooshYarEntry.COLUMN_NAME)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED_NAME)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_NAME)),
                    //////////////////////////
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_HW_ENABLE)) == 1 ,
                    cursor.getString(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_HW_URL)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_HW_PORT)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_HW_INTERVAL_DATA)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_HW_INTERVAL_LIVE)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED_SERVER_HW)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_SERVER_HW)),
                    //////////////////////////
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_ANDROID_ENABLE)) == 1 ,
                    cursor.getString(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_ANDROID_URL)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_ANDROID_PORT)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_ANDROID_INTERVAL_DATA)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_ANDROID_INTERVAL_LIVE)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED_SERVER_ANDROID)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_SERVER_ANDROID)),
                    //////////////////////////
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_NTP_ENABLE)) == 1 ,
                    cursor.getString(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_NTP_URL)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_NTP_PORT)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_NTP_INTERVAL_DATA)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_NTP_INTERVAL_LIVE)),
                    cursor.getFloat(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_NTP_TIME_ZONE)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED_SERVER_NTP)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_SERVER_NTP)),
                    //////////////////////////
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_GPS_ENABLE)) == 1 ,
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_GPS_INTERVAL_REFRESH)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED_GPS)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_GPS)),
                    //////////////////////////
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SMS_ENABLE)) == 1 ,
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SMS_INTERVAL_DATA)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED_SMS)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_SMS)),
                    //////////////////////////
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_WIFI_ENABLE)) == 1,
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_WIFI_INTERVAL_DATA)),
                    cursor.getString(cursor.getColumnIndex(HooshYarEntry.COLUMN_WIFI_SERIAL)),
                    cursor.getString(cursor.getColumnIndex(HooshYarEntry.COLUMN_WIFI_SSID)),
                    cursor.getString(cursor.getColumnIndex(HooshYarEntry.COLUMN_WIFI_PASS)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED_WIFI)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_WIFI)),
                    //////////////////////////
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_BLUETOOTH_ENABLE)) == 1 ,
                    cursor.getString(cursor.getColumnIndex(HooshYarEntry.COLUMN_BLUETOOTH_SERIAL)),
                    cursor.getString(cursor.getColumnIndex(HooshYarEntry.COLUMN_BLUETOOTH_HOST)),
                    cursor.getString(cursor.getColumnIndex(HooshYarEntry.COLUMN_BLUETOOTH_PASS)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_BLUETOOTH_INTERVAL_DATA)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED_BLUETOOTH)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_BLUETOOTH)),
                    //////////////////////////
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_INSTALL_STATUS)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_INSTALL_TIME)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED_INSTALL)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_INSTALL)),
                    //////////////////////////
                    cursor.getString(cursor.getColumnIndex(HooshYarEntry.COLUMN_SIMCARD_NUMBER)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED_SIMCARD_NUMBER)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_SIMCARD_NUMBER)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED_IO)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_IO)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_SYNCED))==1
            );
            if (!cursor.moveToNext())
                break;
        }
        cursor.close();
        //////////////////////////////////////////////////////////
        return places;
    }

    public static HooshYar[] showAll(int idPlace) throws Exception {
        String[] projection = {
                HooshYarEntry.COLUMN_ID_PLACE,
                HooshYarEntry.COLUMN_IS_SYNCED_ID_PLACE,
                HooshYarEntry.COLUMN_IS_FLAG_ID_PLACE,
                HooshYarEntry._ID,
                HooshYarEntry.COLUMN_SERIAL_NUMBER,
                HooshYarEntry.COLUMN_NAME,
                HooshYarEntry.COLUMN_ENABLE,
                HooshYarEntry.COLUMN_IS_SYNCED_NAME,
                HooshYarEntry.COLUMN_IS_FLAG_NAME,
                /////////////////////////////////////////////
                HooshYarEntry.COLUMN_SERVER_HW_ENABLE,
                HooshYarEntry.COLUMN_SERVER_HW_URL,
                HooshYarEntry.COLUMN_SERVER_HW_PORT,
                HooshYarEntry.COLUMN_SERVER_HW_INTERVAL_DATA,
                HooshYarEntry.COLUMN_SERVER_HW_INTERVAL_LIVE,
                HooshYarEntry.COLUMN_IS_SYNCED_SERVER_HW,
                HooshYarEntry.COLUMN_IS_FLAG_SERVER_HW,
                /////////////////////////////////////////////
                HooshYarEntry.COLUMN_SERVER_ANDROID_ENABLE,
                HooshYarEntry.COLUMN_SERVER_ANDROID_URL,
                HooshYarEntry.COLUMN_SERVER_ANDROID_PORT,
                HooshYarEntry.COLUMN_SERVER_ANDROID_INTERVAL_DATA,
                HooshYarEntry.COLUMN_SERVER_ANDROID_INTERVAL_LIVE,
                HooshYarEntry.COLUMN_IS_SYNCED_SERVER_ANDROID,
                HooshYarEntry.COLUMN_IS_FLAG_SERVER_ANDROID,
                /////////////////////////////////////////////
                HooshYarEntry.COLUMN_SERVER_NTP_ENABLE,
                HooshYarEntry.COLUMN_SERVER_NTP_URL,
                HooshYarEntry.COLUMN_SERVER_NTP_PORT,
                HooshYarEntry.COLUMN_SERVER_NTP_INTERVAL_DATA,
                HooshYarEntry.COLUMN_SERVER_NTP_INTERVAL_LIVE,
                HooshYarEntry.COLUMN_SERVER_NTP_TIME_ZONE,
                HooshYarEntry.COLUMN_IS_SYNCED_SERVER_NTP,
                HooshYarEntry.COLUMN_IS_FLAG_SERVER_NTP,
                /////////////////////////////////////////////
                HooshYarEntry.COLUMN_GPS_ENABLE,
                HooshYarEntry.COLUMN_GPS_INTERVAL_REFRESH,
                HooshYarEntry.COLUMN_IS_SYNCED_GPS,
                HooshYarEntry.COLUMN_IS_FLAG_GPS,
                /////////////////////////////////////////////
                HooshYarEntry.COLUMN_SMS_ENABLE,
                HooshYarEntry.COLUMN_SMS_INTERVAL_DATA,
                HooshYarEntry.COLUMN_IS_SYNCED_SMS,
                HooshYarEntry.COLUMN_IS_FLAG_SMS,
                /////////////////////////////////////////////
                HooshYarEntry.COLUMN_WIFI_ENABLE,
                HooshYarEntry.COLUMN_WIFI_INTERVAL_DATA,
                HooshYarEntry.COLUMN_WIFI_SERIAL,
                HooshYarEntry.COLUMN_WIFI_SSID,
                HooshYarEntry.COLUMN_WIFI_PASS,
                HooshYarEntry.COLUMN_IS_SYNCED_WIFI,
                HooshYarEntry.COLUMN_IS_FLAG_WIFI,
                /////////////////////////////////////////////
                HooshYarEntry.COLUMN_BLUETOOTH_ENABLE,
                HooshYarEntry.COLUMN_BLUETOOTH_SERIAL,
                HooshYarEntry.COLUMN_BLUETOOTH_HOST,
                HooshYarEntry.COLUMN_BLUETOOTH_PASS,
                HooshYarEntry.COLUMN_BLUETOOTH_INTERVAL_DATA,
                HooshYarEntry.COLUMN_IS_SYNCED_BLUETOOTH,
                HooshYarEntry.COLUMN_IS_FLAG_BLUETOOTH,
                /////////////////////////////////////////////
                HooshYarEntry.COLUMN_INSTALL_STATUS,
                HooshYarEntry.COLUMN_INSTALL_TIME,
                HooshYarEntry.COLUMN_IS_SYNCED_INSTALL,
                HooshYarEntry.COLUMN_IS_FLAG_INSTALL,
                /////////////////////////////////////////////
                HooshYarEntry.COLUMN_SIMCARD_NUMBER,
                HooshYarEntry.COLUMN_IS_SYNCED_SIMCARD_NUMBER,
                HooshYarEntry.COLUMN_IS_FLAG_SIMCARD_NUMBER,
                HooshYarEntry.COLUMN_IS_SYNCED_IO,
                HooshYarEntry.COLUMN_IS_FLAG_IO,
                HooshYarEntry.COLUMN_IS_SYNCED,
                HooshYarEntry.COLUMN_IS_FLAG_SYNCED,
        };

        String sortOrder = HooshYarEntry._ID ;//+ " ASC LIMIT 20";//TODO: Handle limitation
        String selection = HooshYarEntry.COLUMN_ID_PLACE + " = ? ";
        String[] selectionArgs = {Integer.toString(idPlace)};
        //////////////////////////////////////////////////////////
        Cursor cursor = DbHelper.readableDatabase.query(
                HooshYarEntry.TABLE_NAME,   // The table to query
                projection,             // The array of columns to return (pass null to get all)
                selection,                     // The columns for the WHERE clause
                selectionArgs,                     // The values for the WHERE clause
                null,                   // don't group the rows
                null,                   // don't filter by row groups
                sortOrder               // The sort order
        );
        //////////////////////////////////////////////////////////
        if (cursor == null) {
            return null;
        }
        if(cursor.getCount() <= 0) {
            cursor.close();
            return null;
        }
        //////////////////////////////////////////////////////////
        cursor.moveToFirst();
        HooshYar[] places = new HooshYar[cursor.getCount()];

        //////////////////////////////////////////////////////////
        for (int i = 0; i < places.length; i++) {
            places[i] = new HooshYar(
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_ID_PLACE)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED_ID_PLACE)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_ID_PLACE)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry._ID)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_ENABLE)) == 1,
                    cursor.getString(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERIAL_NUMBER)),
                    cursor.getString(cursor.getColumnIndex(HooshYarEntry.COLUMN_NAME)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED_NAME)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_NAME)),
                    //////////////////////////
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_HW_ENABLE)) == 1 ,
                    cursor.getString(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_HW_URL)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_HW_PORT)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_HW_INTERVAL_DATA)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_HW_INTERVAL_LIVE)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED_SERVER_HW)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_SERVER_HW)),
                    //////////////////////////
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_ANDROID_ENABLE)) == 1 ,
                    cursor.getString(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_ANDROID_URL)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_ANDROID_PORT)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_ANDROID_INTERVAL_DATA)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_ANDROID_INTERVAL_LIVE)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED_SERVER_ANDROID)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_SERVER_ANDROID)),
                    //////////////////////////
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_NTP_ENABLE)) == 1 ,
                    cursor.getString(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_NTP_URL)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_NTP_PORT)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_NTP_INTERVAL_DATA)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_NTP_INTERVAL_LIVE)),
                    cursor.getFloat(cursor.getColumnIndex(HooshYarEntry.COLUMN_SERVER_NTP_TIME_ZONE)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED_SERVER_NTP)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_SERVER_NTP)),
                    //////////////////////////
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_GPS_ENABLE)) == 1 ,
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_GPS_INTERVAL_REFRESH)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED_GPS)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_GPS)),
                    //////////////////////////
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SMS_ENABLE)) == 1 ,
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_SMS_INTERVAL_DATA)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED_SMS)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_SMS)),
                    //////////////////////////
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_WIFI_ENABLE)) == 1,
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_WIFI_INTERVAL_DATA)),
                    cursor.getString(cursor.getColumnIndex(HooshYarEntry.COLUMN_WIFI_SERIAL)),
                    cursor.getString(cursor.getColumnIndex(HooshYarEntry.COLUMN_WIFI_SSID)),
                    cursor.getString(cursor.getColumnIndex(HooshYarEntry.COLUMN_WIFI_PASS)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED_WIFI)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_WIFI)),
                    //////////////////////////
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_BLUETOOTH_ENABLE)) == 1 ,
                    cursor.getString(cursor.getColumnIndex(HooshYarEntry.COLUMN_BLUETOOTH_SERIAL)),
                    cursor.getString(cursor.getColumnIndex(HooshYarEntry.COLUMN_BLUETOOTH_HOST)),
                    cursor.getString(cursor.getColumnIndex(HooshYarEntry.COLUMN_BLUETOOTH_PASS)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_BLUETOOTH_INTERVAL_DATA)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED_BLUETOOTH)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_BLUETOOTH)),
                    //////////////////////////
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_INSTALL_STATUS)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_INSTALL_TIME)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED_INSTALL)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_INSTALL)),
                    //////////////////////////
                    cursor.getString(cursor.getColumnIndex(HooshYarEntry.COLUMN_SIMCARD_NUMBER)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED_SIMCARD_NUMBER)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_SIMCARD_NUMBER)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED_IO)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_IO)),
                    cursor.getLong(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_SYNCED)),
                    cursor.getInt(cursor.getColumnIndex(HooshYarEntry.COLUMN_IS_FLAG_SYNCED))==1
            );
            if (!cursor.moveToNext())
                break;
        }
        cursor.close();
        //////////////////////////////////////////////////////////
        return places;
    }

    public static String showName(int id) throws Exception {
        String[] projection = {
                HooshYarEntry.COLUMN_NAME,
        };

        String sortOrder =
                HooshYarEntry._ID ;//+ " ASC LIMIT 10";//TODO: Handle limitation
        // Filter results WHERE "title" = 'My Title'
        String selection = HooshYarEntry._ID + " = ? ";
        String[] selectionArgs = {Integer.toString(id)};
        //////////////////////////////////////////////////////////
        Cursor cursor = DbHelper.readableDatabase.query(
                HooshYarEntry.TABLE_NAME,   // The table to query
                projection,             // The array of columns to return (pass null to get all)
                selection,                     // The columns for the WHERE clause
                selectionArgs,                     // The values for the WHERE clause
                null,                   // don't group the rows
                null,                   // don't filter by row groups
                sortOrder               // The sort order
        );
        //////////////////////////////////////////////////////////
        if (cursor == null) {
            return null;
        }
        if(cursor.getCount() <= 0) {
            cursor.close();
            return null;
        }
        //////////////////////////////////////////////////////////
        cursor.moveToFirst();
        String name = cursor.getString(cursor.getColumnIndex(HooshYarEntry.COLUMN_NAME));
        cursor.close();
        //////////////////////////////////////////////////////////
        if(name== null)
        {name = " ";}
        return name;
    }
}
