macro_command main()

bool sw_off, led_auto, led_manual
bool plc_off, plc_auto, plc_manual
bool sv1, sv2, sv3
bool plc_sv1, plc_sv2, plc_sv3,plc_sv4,plc_sv5,plc_sv6

GetData(sw_off, "Local HMI", LB, 002, 1)

// ถ้า sw_off ถูกกด
if sw_off == 1 then
    // ปิดทุกอย่างใน HMI
    led_auto = 0
    led_manual = 0
    sv1 = 0
    sv2 = 0
    sv3 = 0
    
    // ส่งค่าไปยัง HMI
    SetData(led_auto, "Local HMI", LB, 000, 1)
    SetData(led_manual, "Local HMI", LB, 001, 1)
    SetData(sv1, "Local HMI", LB, 003, 1)
    SetData(sv2, "Local HMI", LB, 004, 1)
    SetData(sv3, "Local HMI", LB, 005, 1)
    
    // ปิดทุกอย่างใน PLC
    plc_auto = 0
    plc_manual = 0
    plc_sv1 = 0
    plc_sv2 = 0
    plc_sv3 = 0
    plc_sv4 = 0
    plc_sv5 = 0
    plc_sv6 = 0
    plc_off = 1
    
    // ส่งค่าไปยัง PLC
    SetData(plc_auto, "OMRON CJ/CS/CP", H_Bit, 000, 1)
    SetData(plc_manual, "OMRON CJ/CS/CP", H_Bit, 001, 1)
    SetData(plc_sv1, "OMRON CJ/CS/CP", H_Bit, 003, 1)
    SetData(plc_sv2, "OMRON CJ/CS/CP", H_Bit, 004, 1)
    SetData(plc_sv3, "OMRON CJ/CS/CP", H_Bit, 005, 1)
    SetData(plc_sv4, "OMRON CJ/CS/CP", H_Bit, 006, 1)
    SetData(plc_sv5, "OMRON CJ/CS/CP", H_Bit, 007, 1)
    SetData(plc_sv6, "OMRON CJ/CS/CP", H_Bit, 008, 1)
    SetData(plc_off, "OMRON CJ/CS/CP", H_Bit, 002, 1)
else
    // ถ้าไม่กด sw_off ให้ตั้งค่า plc_off เป็น 0
    plc_off = 0
    SetData(plc_off, "OMRON CJ/CS/CP", H_Bit, 002, 1)
end if

end macro_command