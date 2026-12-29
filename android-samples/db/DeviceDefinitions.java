package com.isfbehzad.hooshyar.db;


public class DeviceDefinitions {

    public static final int BUF_SIZE_SHOW_DEBUG_MESSAGE_SETTING = 32;

    public static final int SYNCHRONIZE_DEVICE_ANDROID = 0x00;
    public static final int SYNCHRONIZE_DEVICE_HW = 0x01;
    public static final int SYNCHRONIZE_DEVICE_WAIT_ANDROID = 0x02;
    public static final int SYNCHRONIZE_DEVICE_WAIT_HW = 0x03;
    public static final int SYNCHRONIZE_NEVER_SYNCED = 0x04;
    public static final int SYNCHRONIZED = 0x05;
    public static final int SYNCHRONIZING = 0x06;

    public static final int DEVICE_STATUS_INSTALLING = 0x00;
    public static final int DEVICE_STATUS_INSTALLED = 0x01;
    //////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////
    public static final int BUF_SIZE_PROGRAM_REACT_PROPERTY = 1;
    public static final int BUF_SIZE_PROGRAM_REACT_DESTINATION = 4;
    public static final int BUF_SIZE_PROGRAM_MANUAL = 4;
    //////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////
    public static final int COMMAND_NO_CMD = 0x0000;
    public static final int COMMAND_DEVICE_RST_ANDROID_CMD = 0x0001;

    public static final int COMMAND_DEVICE_SYNC_HW = 0xFFFE;
    public static final int COMMAND_DEVICE_SYNC_ANDROID = 0xFFFF;
    public static final int COMMAND_DEVICE_RST_FACTORY = 0xEEEE;    //RESET TO FACTORY -- Ereasing memory and Setting default configuration
    public static final int COMMAND_DEVICE_RST_HW = 0xEEE0;
    public static final int COMMAND_DEVICE_RST_EVENT = 0xEEE1;



    public static final int COMMAND_DEVICE_SPECIAL = 0x7000;
    public static final int COMMAND_DEVICE_SHOW_MESSAGE = 0x7001;

    //////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////
    public static final int INTERPRET_COMMANDS_HW_AND_USERS = 0x2000;
    public static final int INTERPRET_COMMANDS_USER = 0x2020;
    public static final int INTERPRET_COMMANDS_IO = 0x2100;
    public static final int INTERPRET_COMMANDS_PROG_MONTH = 0x2200;
    public static final int INTERPRET_COMMANDS_PROG_MANUAL = 0x2300;
    public static final int INTERPRET_COMMANDS_PROG_REACT_TO_INPUT = 0x2400;
    //////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////
    public static final int INTERPRET_COMMANDS_NAME = 0x2000;
    public static final int INTERPRET_COMMANDS_HW_SERVER = 0x2001;
    public static final int INTERPRET_COMMANDS_ANDROID_SERVER = 0x2002;
    public static final int INTERPRET_COMMANDS_NTP_SERVER = 0x2003;
    public static final int INTERPRET_COMMANDS_ENABLE_GPS = 0x2004;
    public static final int INTERPRET_COMMANDS_ENABLE_SMS = 0x2005;
    public static final int INTERPRET_COMMANDS_ENABLE_WIFI = 0x2006;
    public static final int INTERPRET_COMMANDS_ENABLE_BLUETOOTH = 0x2007;
    public static final int INTERPRET_COMMANDS_INSTALL_STATUS = 0x2008;
    public static final int INTERPRET_COMMANDS_GPS_DATA = 0x2009;
    public static final int INTERPRET_COMMANDS_SIMCARD_INSTALL = 0x200A;
    public static final int INTERPRET_COMMANDS_PLACE_ADDRESS = 0x200B;
    public static final int INTERPRET_COMMANDS_PLACE_TELLS = 0x200C;
    public static final int INTERPRET_COMMANDS_PLACE_COMMENT = 0x200D;
    public static final int INTERPRET_COMMANDS_PLACE_IMAGE = 0x200E;
    public static final int INTERPRET_COMMANDS_PLACE_IMAGE_EMPTY = 0x0000;
    public static final int INTERPRET_COMMANDS_DEVICE_STATUS = 0x2010;
    //////////////////////////////////////////////////////////////////
    public static final int INTERPRET_COMMANDS_IO01 = 0x2101;
    public static final int INTERPRET_COMMANDS_IO02 = 0x2102;
    public static final int INTERPRET_COMMANDS_IO03 = 0x2103;
    public static final int INTERPRET_COMMANDS_IO04 = 0x2104;
    public static final int INTERPRET_COMMANDS_IO05 = 0x2105;
    public static final int INTERPRET_COMMANDS_IO06 = 0x2106;
    public static final int INTERPRET_COMMANDS_IO07 = 0x2107;
    public static final int INTERPRET_COMMANDS_IO08 = 0x2108;
    public static final int INTERPRET_COMMANDS_IO09 = 0x2109;
    public static final int INTERPRET_COMMANDS_IO0A = 0x210A;
    //////////////////////////////////////////////////////////////////
    public static final int INTERPRET_COMMANDS_USER01 = 0x2021;
    public static final int INTERPRET_COMMANDS_USER02 = 0x2022;
    public static final int INTERPRET_COMMANDS_USER03 = 0x2023;
    public static final int INTERPRET_COMMANDS_USER04 = 0x2024;
    public static final int INTERPRET_COMMANDS_USER05 = 0x2025;
    public static final int INTERPRET_COMMANDS_USER06 = 0x2026;
    public static final int INTERPRET_COMMANDS_USER07 = 0x2027;
    public static final int INTERPRET_COMMANDS_USER08 = 0x2028;
    public static final int INTERPRET_COMMANDS_USER09 = 0x2029;
    public static final int INTERPRET_COMMANDS_USER0A = 0x202A;
    //////////////////////////////////////////////////////////////////
    public static final int INTERPRET_COMMANDS_PROG_MONTH01 = 0x2201;
    public static final int INTERPRET_COMMANDS_PROG_MONTH02 = 0x2202;
    public static final int INTERPRET_COMMANDS_PROG_MONTH03 = 0x2203;
    public static final int INTERPRET_COMMANDS_PROG_MONTH04 = 0x2204;
    public static final int INTERPRET_COMMANDS_PROG_MONTH05 = 0x2205;
    public static final int INTERPRET_COMMANDS_PROG_MONTH06 = 0x2206;
    public static final int INTERPRET_COMMANDS_PROG_MONTH07 = 0x2207;
    public static final int INTERPRET_COMMANDS_PROG_MONTH08 = 0x2208;
    public static final int INTERPRET_COMMANDS_PROG_MONTH09 = 0x2209;
    public static final int INTERPRET_COMMANDS_PROG_MONTH0A = 0x220A;
    //////////////////////////////////////////////////////////////////
    public static final int INTERPRET_COMMANDS_PROG_MANUAL01 = 0x2301;
    public static final int INTERPRET_COMMANDS_PROG_MANUAL02 = 0x2302;
    public static final int INTERPRET_COMMANDS_PROG_MANUAL03 = 0x2303;
    public static final int INTERPRET_COMMANDS_PROG_MANUAL04 = 0x2304;
    public static final int INTERPRET_COMMANDS_PROG_MANUAL05 = 0x2305;
    public static final int INTERPRET_COMMANDS_PROG_MANUAL06 = 0x2306;
    public static final int INTERPRET_COMMANDS_PROG_MANUAL07 = 0x2307;
    public static final int INTERPRET_COMMANDS_PROG_MANUAL08 = 0x2308;
    public static final int INTERPRET_COMMANDS_PROG_MANUAL09 = 0x2309;
    public static final int INTERPRET_COMMANDS_PROG_MANUAL0A = 0x230A;
    //////////////////////////////////////////////////////////////////
    public static final int INTERPRET_COMMANDS_PROG_REACT_TO_INPUT01 = 0x2401;
    public static final int INTERPRET_COMMANDS_PROG_REACT_TO_INPUT02 = 0x2402;
    public static final int INTERPRET_COMMANDS_PROG_REACT_TO_INPUT03 = 0x2403;
    public static final int INTERPRET_COMMANDS_PROG_REACT_TO_INPUT04 = 0x2404;
    public static final int INTERPRET_COMMANDS_PROG_REACT_TO_INPUT05 = 0x2405;
    public static final int INTERPRET_COMMANDS_PROG_REACT_TO_INPUT06 = 0x2406;
    public static final int INTERPRET_COMMANDS_PROG_REACT_TO_INPUT07 = 0x2407;
    public static final int INTERPRET_COMMANDS_PROG_REACT_TO_INPUT08 = 0x2408;
    public static final int INTERPRET_COMMANDS_PROG_REACT_TO_INPUT09 = 0x2409;
    public static final int INTERPRET_COMMANDS_PROG_REACT_TO_INPUT0A = 0x240A;
    //////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////
    public static final int COMMAND_DEVICE_CLOCK = 0x2500;


    //////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////
    public static final int INTERPRET_EVENTS = 0x2F00;
    public static final int INTERPRET_EVENT_GSM_BATTERY_STATUS = 0x2F01;
    public static final int INTERPRET_EVENT_GSM_SIGNAL_STATUS = 0x2F02;
    public static final int INTERPRET_EVENT_GSM_CALL_STATUS = 0x2F03;
    public static final int INTERPRET_EVENT_IO_STATUS = 0x2F04;
    public static final int INTERPRET_EVENT_USER_STATUS = 0x2F05;
    public static final int INTERPRET_EVENT_GSM_OPERATOR_STATUS = 0x2F06;
    public static final int INTERPRET_EVENT_SYSTEM_START = 0x2F07;
    //////////////////////////////////////////////////////////////////
    public static final char COMMAND_TYPE_INSERT = 'i';
    public static final char COMMAND_TYPE_ACKNOWLEDGEMENT = 'a';

    public static final int CONNECTION_TYPE_INTERNAL = 0x10;
    public static final int CONNECTION_TYPE_SMS = 0x11;
    public static final int CONNECTION_TYPE_GPRS_INTERNET = 0x12;
    public static final int CONNECTION_TYPE_BLUETOOTH = 0x13;
    public static final int CONNECTION_TYPE_WIFI_LOCAL = 0x14;
    public static final int CONNECTION_TYPE_WIFI_INTERNET = 0x15;
    //////////////////////////////////////////////////////////////////
    public static final int IMAGE_WIDTH_SIZE = 144;
    public static final int IMAGE_HEIGHT_SIZE = 132;
    public static final int BUF_SIZE_MEMORY_BYTES_PER_PAGE = 528;
    public static final int DEFAULT_IMAGE_SIZE = (IMAGE_WIDTH_SIZE * IMAGE_HEIGHT_SIZE);   //144 * 132 == 528* 36
    public static final int DEFAULT_IMAGE_PART_SIZE = (BUF_SIZE_MEMORY_BYTES_PER_PAGE / 2);

    public static final int DEVICE_BLUETOOTH_SERIAL_SIZE = 18;
    public static final int DEVICE_BLUETOOTH_HOST_SIZE = 18;
    public static final int DEVICE_BLUETOOTH_PASS_SIZE = 18;

    public static final int DEVICE_WIFI_SERIAL_SIZE = 18;
    public static final int DEVICE_WIFI_SSID_SIZE = 24;
    public static final int DEVICE_WIFI_PASS_SIZE = 24;

    public static final int DEVICE_SERVER_URL_SIZE = 64;


    public static final int DEVICE_SERIAL_SIZE = 48;
    public static final int DEVICE_NAME_SIZE = 48;
    public static final int DEVICE_PLACE_SIZE = 48;
    public static final int DEVICE_PLACE_ADDRESS_SIZE = 256;
    public static final int DEVICE_PLACE_COMMENT_SIZE = 128;


    public static final int DEVICE_IO_NAME_SIZE = 32;
    public static final int DEVICE_PHONE_NUMBER_SIZE = 16;

    public static final int USER_PHONE_NUMBER_SIZE = 16;
    public static final int USER_SERIAL_NUMBER_SIZE = 48;
    public static final int USER_NAME_SIZE = 16;
    public static final int USER_PASS_SIZE = 16;

    public static final int DEVICE_USER_COUNT = 10;

    public static final int DEVICE_INPUT_COUNT = 10;
    public static final int DEVICE_OUTPUT_COUNT = 10;

    public static final int DEVICE_IO_PROGRAM_MONTH_ENABLE = 0x01;
    public static final int DEVICE_IO_PROGRAM_MONTH_DISABLE = 0x00;
    public static final int DEVICE_IO_PROGRAM_MONTH_COUNT_PER_DAY = 20;

    public static final int DEVICE_IO_PROGRAM_MANUAL = 0x00;
    public static final int DEVICE_IO_PROGRAM_MONTHLY = 0x01;
    public static final int DEVICE_IO_PROGRAM_REACT_TO_INPUT = 0x02;
    public static final int DEVICE_IO_PROGRAM_RHYTHMIC = 0x03;
    public static final int DEVICE_IO_PROGRAM_IMMEDIATE = 0x04;
    public static final int DEVICE_IO_PROGRAM_RANDOM = 0x05;
    public static final int DEVICE_IO_PROGRAM_INVERT_WITH_DELAY = 0x06;
    public static final int DEVICE_IO_PROGRAM_INPUT_SIGNAL = 0x0F;
    public static final int DEVICE_IO_PROGRAM_INPUT_SIGNAL_DIR_SAME_AS = 0x00;
    public static final int DEVICE_IO_PROGRAM_INPUT_SIGNAL_DIR_INVERSE = 0x01;

    public static final int DEVICE_IO_ACCESS_TYPE_NOTHING = 0x00;
    /***
     * READ STATUS AND EVENTS
     */
    public static final int DEVICE_IO_ACCESS_TYPE_MONITOR = 0x01;
    /***
     * SETTING AND MONITOR
     */
    public static final int DEVICE_IO_ACCESS_TYPE_EXECUTE = 0x03;
    /***
     * ADD/REMOVE NEW USER, SETTING AND MONITOR
     */
    public static final int DEVICE_IO_ACCESS_TYPE_MANAGER = 0x07;
    /***
     * ALL
     */
    public static final int DEVICE_IO_ACCESS_TYPE_ADMIN = 0x0F;

    public static final int DEVICE_IO_PRIORITY_LOW = 0x00;
    public static final int DEVICE_IO_PRIORITY_MIDD = 0x30;
    public static final int DEVICE_IO_PRIORITY_NORM_BELOW = 0x40;
    public static final int DEVICE_IO_PRIORITY_NORM = 0x50;
    public static final int DEVICE_IO_PRIORITY_NORM_ABOVE = 0x60;
    public static final int DEVICE_IO_PRIORITY_HIGH = 0x70;


    public static final int DEVICE_IO_TYPE_OUTPUT = 0x00;
    public static final int DEVICE_IO_TYPE_INPUT = 0x20;

    public static final int DEVICE_IO_ENABLE  = 0x10;
    public static final int DEVICE_IO_DISABLE  = 0x00;

    public static final int DEVICE_IO_STATUS_STATUS_3 = 0xC0;
    public static final int DEVICE_IO_STATUS_STATUS_2 = 0x80;
    public static final int DEVICE_IO_STATUS_HIGH = 0x40;
    public static final int DEVICE_IO_STATUS_LOW = 0x00;

    public static final int DEVICE_GSM_ID_SIZE = 24;

    public static final int DEVICE_GSM_ACTIVITY_READY = 0x00;
    public static final int DEVICE_GSM_ACTIVITY_UNKNOWN = 0x02;
    public static final int DEVICE_GSM_ACTIVITY_RINGING = 0x03;
    public static final int DEVICE_GSM_ACTIVITY_CALL_IN_PROGRESS = 0x04;

    public static final int DEVICE_GSM_NET_DISABLE_URC_REG      = 0x00;
    public static final int DEVICE_GSM_NET_ENABLE_URC_REG   = 0x01;
    public static final int DEVICE_GSM_NET_ENABLE_URC_LOC_INFO   = 0x02;

    public static final int DEVICE_GSM_NET_NOT_REG_NOT_SEARCHING = 0x00;
    public static final int DEVICE_GSM_NET_HOME_REG = 0x01;
    public static final int DEVICE_GSM_NET_NOT_REG_SEARCHING= 0x02;
    public static final int DEVICE_GSM_NET_REG_DENIED = 0x03;
    public static final int DEVICE_GSM_NET_UNKNOWN = 0x04;
    public static final int DEVICE_GSM_NET_ROAMING_REG = 0x05;


    public static final int DEVICE_ENABLE = 0x80;
    public static final int DEVICE_DISABLE = 0x00;


	/*
	RSSI  			 dBm			Condition

		2					-109			Marginal
		3					-107			Marginal
		4					-105			Marginal
		5					-103			Marginal
		6					-101			Marginal
		7					-99				Marginal
		8					-97				Marginal
		9					-95				Marginal
		10				-93				OK
		11				-91				OK
		12				-89				OK
		13				-87				OK
		14				-85				OK
		15				-83				Good
		16				-81				Good
		17				-79				Good
		18				-77				Good
		19				-75				Good
		20				-73				Excellent
		21				-71				Excellent
		22				-69				Excellent
		23				-67				Excellent
		24				-65				Excellent
		25				-63				Excellent
		26				-61				Excellent
		27				-59				Excellent
		28				-57				Excellent
		29				-55				Excellent
		30				-53				Excellent
	*/
}
