#pragma once
#include <string>
struct pelanggan{
    std::string ID;
    std::string NAMA;
    std::string LOKASI;
    int GOLONGAN;
    double TARGETBULANAN;
    double METERTERAKHIR;
};

struct history{
    int ID = 0;
    std::string PELANGGANID;
    int PERIODE = 0;
    double METERAWAL = 0.0;
    double METERAKHIR = 0.0;
    double USAGEAIR = 0.0;
    double BILL = 0.0;
    std::string KATEGORIPEMAKAIAN = "Normal";
};