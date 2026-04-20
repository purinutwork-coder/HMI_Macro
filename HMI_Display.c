macro_command main()
	bool led_auto,led_manual,led_off
    bool plc_auto, plc_manual, plc_off
    bool sv1,sv2,sv3,sv4,sv5,sv6
    bool plc_sv1, plc_sv2, plc_sv3, plc_sv4, plc_sv5, plc_sv6
    
    // รับค่าโหมดจาก PLC
    GetData(plc_auto, "OMRON CJ/CS/CP", H_Bit, 000, 1)
    GetData(plc_manual, "OMRON CJ/CS/CP", H_Bit, 001, 1)
    GetData(plc_off, "OMRON CJ/CS/CP", H_Bit, 002, 1)
    
    led_auto = plc_auto
    led_manual = plc_manual
    led_off = plc_off
    
    // ส่งค่าโหมดไปยัง HMI (LED)
    SetData(led_auto, "Local HMI", LB, 000, 1)
    SetData(led_manual, "Local HMI", LB, 001, 1)
    SetData(led_off, "Local HMI", LB, 002, 1)

    // รับค่า SV ทั้งหมดจาก PLC
    GetData(plc_sv1, "OMRON CJ/CS/CP", H_Bit, 003, 1)
    GetData(plc_sv2, "OMRON CJ/CS/CP", H_Bit, 004, 1)
    GetData(plc_sv3, "OMRON CJ/CS/CP", H_Bit, 005, 1)
    GetData(plc_sv4, "OMRON CJ/CS/CP", H_Bit, 006, 1)
    GetData(plc_sv5, "OMRON CJ/CS/CP", H_Bit, 007, 1)
    GetData(plc_sv6, "OMRON CJ/CS/CP", H_Bit, 008, 1)
    
    sv1 = plc_sv1
    sv2 = plc_sv2
    sv3 = plc_sv3
    sv4 = plc_sv4
    sv5 = plc_sv5
    sv6 = plc_sv6
    
    // แสดงค่า SV บน HMI ตามโหมด
    if plc_auto == 1 then
        // โหมด Auto: แสดง SV4, SV5, SV6 ที่ LB 003, 004, 005
        SetData(sv4, "Local HMI", LB, 003, 1)
        SetData(sv5, "Local HMI", LB, 004, 1)
        SetData(sv6, "Local HMI", LB, 005, 1)
    else if plc_manual == 1 then
        // โหมด Manual: แสดง SV1, SV2, SV3 ที่ LB 003, 004, 005
        SetData(sv1, "Local HMI", LB, 003, 1)
        SetData(sv2, "Local HMI", LB, 004, 1)
        SetData(sv3, "Local HMI", LB, 005, 1)
    end if

end macro_command