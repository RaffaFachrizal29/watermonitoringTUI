#include <string>
#include <algorithm>
#include <cmath>
#pragma once
std::string formatRupiah(double nominal) {
    long long nilaiBulat = static_cast<long long>(std::llround(nominal));
    bool negatif = nilaiBulat < 0;
    std::string angkaStr = std::to_string(negatif ? -nilaiBulat : nilaiBulat);

    std::string hasil;
    int hitungDigit = 0;
    for (int i = static_cast<int>(angkaStr.size()) - 1; i >= 0; i--) {
        hasil.push_back(angkaStr[i]);
        hitungDigit++;
        if (hitungDigit == 3 && i > 0) {
            hasil.push_back('.');
            hitungDigit = 0;
        }
    }

    if (negatif) {
        hasil.push_back('-');
    }

    std::reverse(hasil.begin(), hasil.end());
    return "Rp." + hasil;
}

void refreshSidebarSummary() {
    labelTercatat->set_text("Data Tercatat  : " + std::to_string(jumlahTotalPencatatanData));
    labelTercatat->fg_color = cpptui::Color(147, 197, 253);

    labelPending->set_text("Data Pending   : " + std::to_string(jumlahTotalDataOngoing));
    labelPending->fg_color = cpptui::Color(147, 197, 253);

    if (statusSaveData) {
        labelStatusSaveData->set_text("[OK] Tersimpan");
        labelStatusSaveData->fg_color = cpptui::Color(86, 204, 138);
    } else {
        labelStatusSaveData->set_text("[*] Belum Tersimpan");
        labelStatusSaveData->fg_color = cpptui::Color(240, 192, 85);
    }
}

const std::string FILE_PELANGGAN = "data_pelanggan.txt";
const std::string FILE_PENCATATAN = "data_pencatatan.txt";

bool simpanKeFile() {
    std::ofstream outPelanggan(FILE_PELANGGAN);
    if (!outPelanggan.is_open()) {
        return false;
    }

    outPelanggan << jumlahTotalData << "\n";
    for (int i = 0; i < jumlahTotalData; i++) {
        outPelanggan << dataUserPelanggan[i].ID << "|"
                     << dataUserPelanggan[i].NAMA << "|"
                     << dataUserPelanggan[i].LOKASI << "|"
                     << dataUserPelanggan[i].GOLONGAN << "|"
                     << dataUserPelanggan[i].TARGETBULANAN << "|"
                     << dataUserPelanggan[i].METERTERAKHIR << "\n";
    }
    outPelanggan.close();

    std::ofstream outPencatatan(FILE_PENCATATAN);
    if (!outPencatatan.is_open()) {
        return false;
    }

    outPencatatan << jumlahTotalPencatatanData << "\n";
    for (int i = 0; i < jumlahTotalPencatatanData; i++) {
        outPencatatan << dataPencatatan[i].ID << "|"
                      << dataPencatatan[i].PELANGGANID << "|"
                      << dataPencatatan[i].PERIODE << "|"
                      << dataPencatatan[i].METERAWAL << "|"
                      << dataPencatatan[i].METERAKHIR << "|"
                      << dataPencatatan[i].USAGEAIR << "|"
                      << dataPencatatan[i].BILL << "|"
                      << dataPencatatan[i].KATEGORIPEMAKAIAN << "\n";
    }
    outPencatatan.close();

    statusSaveData = true;
    refreshSidebarSummary();
    return true;
}

bool bacaDariFile() {
    std::ifstream inPelanggan(FILE_PELANGGAN);
    std::ifstream inPencatatan(FILE_PENCATATAN);
    if (!inPelanggan.is_open()) {
        return false;
    }

    int countPelanggan = 0;
    std::string line;
    if (!std::getline(inPelanggan, line)) {
        return false;
    }
    countPelanggan = std::stoi(line);
    if (countPelanggan < 0) countPelanggan = 0;
    if (countPelanggan > dataMax) countPelanggan = dataMax;

    jumlahTotalData = 0;
    for (int i = 0; i < countPelanggan && std::getline(inPelanggan, line); i++) {
        if (line.empty()) continue;
        std::string parts[6];
        size_t pos = 0, prev = 0;
        int idx = 0;
        while (idx < 5 && (pos = line.find('|', prev)) != std::string::npos) {
            parts[idx++] = line.substr(prev, pos - prev);
            prev = pos + 1;
        }
        parts[idx] = line.substr(prev);

        dataUserPelanggan[jumlahTotalData].ID = parts[0];
        dataUserPelanggan[jumlahTotalData].NAMA = parts[1];
        dataUserPelanggan[jumlahTotalData].LOKASI = parts[2];
        dataUserPelanggan[jumlahTotalData].GOLONGAN = std::stoi(parts[3]);
        dataUserPelanggan[jumlahTotalData].TARGETBULANAN = std::stod(parts[4]);
        dataUserPelanggan[jumlahTotalData].METERTERAKHIR = std::stod(parts[5]);
        jumlahTotalData++;
    }
    inPelanggan.close();

    jumlahTotalPencatatanData = 0;
    if (inPencatatan.is_open() && std::getline(inPencatatan, line)) {
        int countCatat = std::stoi(line);
        if (countCatat < 0) countCatat = 0;
        if (countCatat > maxDataPencatatan) countCatat = maxDataPencatatan;

        for (int i = 0; i < countCatat && std::getline(inPencatatan, line); i++) {
            if (line.empty()) continue;
            std::string parts[8];
            size_t pos = 0, prev = 0;
            int idx = 0;
            while (idx < 7 && (pos = line.find('|', prev)) != std::string::npos) {
                parts[idx++] = line.substr(prev, pos - prev);
                prev = pos + 1;
            }
            parts[idx] = line.substr(prev);

            dataPencatatan[jumlahTotalPencatatanData].ID = std::stoi(parts[0]);
            dataPencatatan[jumlahTotalPencatatanData].PELANGGANID = parts[1];
            dataPencatatan[jumlahTotalPencatatanData].PERIODE = std::stoi(parts[2]);
            dataPencatatan[jumlahTotalPencatatanData].METERAWAL = std::stod(parts[3]);
            dataPencatatan[jumlahTotalPencatatanData].METERAKHIR = std::stod(parts[4]);
            dataPencatatan[jumlahTotalPencatatanData].USAGEAIR = std::stod(parts[5]);
            dataPencatatan[jumlahTotalPencatatanData].BILL = std::stod(parts[6]);
            dataPencatatan[jumlahTotalPencatatanData].KATEGORIPEMAKAIAN = parts[7];
            jumlahTotalPencatatanData++;
        }
        inPencatatan.close();
    }

    // Hitung ulang jumlah pelanggan yang belum pernah tercatat meter
    int pendingCount = 0;
    for (int i = 0; i < jumlahTotalData; i++) {
        bool sudahAda = false;
        for (int j = 0; j < jumlahTotalPencatatanData; j++) {
            if (dataPencatatan[j].PELANGGANID == dataUserPelanggan[i].ID) {
                sudahAda = true;
                break;
            }
        }
        if (!sudahAda) {
            pendingCount++;
        }
    }
    jumlahTotalDataOngoing = pendingCount;
    statusSaveData = true;
    refreshSidebarSummary();
    return true;
}