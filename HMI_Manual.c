macro_command main()

    bool sw_manual, led_auto, led_off, led_manual
    bool plc_manual, plc_auto, plc_off
    bool sv1, sv2, sv3
    bool plc_sv1, plc_sv2, plc_sv3,plc_sv4,plc_sv5,plc_sv6

    // อ่านค่าจาก HMI
    GetData(sw_manual, "Local HMI", LB, 001, 1)
    GetData(sv1, "Local HMI", LB, 003, 1)
    GetData(sv2, "Local HMI", LB, 004, 1)
    GetData(sv3, "Local HMI", LB, 005, 1)

    // ถ้ากด Manual Mode
    if sw_manual == 1 then
        // ปิดโหมดอื่น (Auto และ Off) ทั้งบน HMI และ PLC
        led_auto = 0
        led_off = 0
        plc_auto = 0
        plc_off = 0
        plc_sv4 = 0
        plc_sv5 = 0
        plc_sv6 = 0

        // เปิดโหมด Manual
        plc_manual = 1
        led_manual = 1  // ถ้ามี LED Manual บน HMI

        // ส่งค่าสถานะโหมดไปยัง HMI และ PLC
        SetData(led_auto, "Local HMI", LB, 000, 1)
        SetData(led_off, "Local HMI", LB, 002, 1)
        SetData(plc_auto, "OMRON CJ/CS/CP", H_Bit, 000, 1)
        SetData(plc_off, "OMRON CJ/CS/CP", H_Bit, 002, 1)
        SetData(plc_manual, "OMRON CJ/CS/CP", H_Bit, 001, 1)
        SetData(led_manual, "Local HMI", LB, 001, 1)  // ถ้ามี LED Manual
        SetData(plc_sv4, "OMRON CJ/CS/CP", H_Bit, 006, 1)
        SetData(plc_sv5, "OMRON CJ/CS/CP", H_Bit, 007, 1)
        SetData(plc_sv6, "OMRON CJ/CS/CP", H_Bit, 008, 1)

    else
        // ถ้าไม่กด Manual ให้ปิดสถานะ Manual
        plc_manual = 0
        SetData(plc_manual, "OMRON CJ/CS/CP", H_Bit, 001, 1)
    end if

    // ส่งค่าสวิตช์ SV1, SV2, SV3 ไป PLC ตามปกติ (ไม่ว่ายังไงก็ส่งค่า)
    plc_sv1 = sv1
    plc_sv2 = sv2
    plc_sv3 = sv3
    SetData(plc_sv1, "OMRON CJ/CS/CP", H_Bit, 003, 1)
    SetData(plc_sv2, "OMRON CJ/CS/CP", H_Bit, 004, 1)
    SetData(plc_sv3, "OMRON CJ/CS/CP", H_Bit, 005, 1)

end macro_command