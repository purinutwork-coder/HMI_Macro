macro_command main()

    bool sw_auto, led_manual, led_off
    bool plc_auto, plc_manual, plc_off
    bool sv4, sv5, sv6
    bool plc_sv1,plc_sv2,plc_sv3,plc_sv4, plc_sv5, plc_sv6

    // อ่านค่าจาก HMI
    GetData(sw_auto, "Local HMI", LB, 000, 1)

    // เมื่อกด Auto Mode
    if sw_auto == 1 then
        // ปิด Manual และ Off ทั้งบน HMI และ PLC
        led_manual = 0
        led_off = 0
        plc_manual = 0  // ⭐ ตั้งค่า PLC ให้ปิด Manual
        plc_off = 0     // ⭐ ตั้งค่า PLC ให้ปิด Off
        plc_sv1 = 0
        plc_sv2 = 0
        plc_sv3 = 0 

        // ส่งค่าทั้ง HMI และ PLC พร้อมกัน
        SetData(led_manual, "Local HMI", LB, 001, 1)
        SetData(led_off, "Local HMI", LB, 002, 1)
        SetData(plc_manual, "OMRON CJ/CS/CP", H_Bit, 001, 1)  // ⭐ ส่งไป PLC!
        SetData(plc_off, "OMRON CJ/CS/CP", H_Bit, 002, 1)     // ⭐ ส่งไป PLC!
        SetData(plc_sv1, "OMRON CJ/CS/CP", H_Bit, 003, 1)
        SetData(plc_sv2, "OMRON CJ/CS/CP", H_Bit, 004, 1)
        SetData(plc_sv3, "OMRON CJ/CS/CP", H_Bit, 005, 1)

        // เปิดโหมด Auto
        plc_auto = 1
        SetData(plc_auto, "OMRON CJ/CS/CP", H_Bit, 000, 1)
    else
        plc_auto = 0
        SetData(plc_auto, "OMRON CJ/CS/CP", H_Bit, 000, 1)
    end if

    // รับค่า Sv4,SV5, SV6 จาก PLC
    GetData(plc_sv4, "OMRON CJ/CS/CP", H_Bit, 006, 1)
    GetData(plc_sv5, "OMRON CJ/CS/CP", H_Bit, 007, 1)
    GetData(plc_sv6, "OMRON CJ/CS/CP", H_Bit, 008, 1)
    
    // แสดงค่า SV บน HMI
    sv4 = plc_sv4
    sv5 = plc_sv5
    sv6 = plc_sv6
    SetData(sv4, "Local HMI", LB, 003, 1)
    SetData(sv5, "Local HMI", LB, 004, 1)
    SetData(sv6, "Local HMI", LB, 005, 1)

end macro_command