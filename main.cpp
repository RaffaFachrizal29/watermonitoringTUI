#include <algorithm>
#include <cstddef>
#include "cpptui.hpp"
#include <memory>
#include <string>
#include <vector>
#include <format>
#include <fstream>
#include "pelanggan.h"

// Global Variable buat Pelanggan stuff
const int dataMax = 999;
pelanggan dataUserPelanggan[dataMax];
int jumlahTotalData = 0;
int jumlahTotalDataOngoing = 0;
bool statusSaveData = false;

// Global Variable Untuk Pencatatan
const int maxDataPencatatan = 5000;
history dataPencatatan[maxDataPencatatan];
int jumlahTotalPencatatanData = 0;

// Variable Menu
std::string activePage = "Home";
    // Summary Menu
    auto labelPending = std::make_shared<cpptui::Label>("Data Pending   : " + std::to_string(jumlahTotalDataOngoing)); // pENDING
    auto labelTercatat = std::make_shared<cpptui::Label>("Data Tercatat  : " + std::to_string(jumlahTotalPencatatanData)); // tercatat
    auto labelStatusSaveData = std::make_shared<cpptui::Label>("[*] Belum Tersimpan");

// Border Kanan
auto borderKanan = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
auto contentKanan = std::make_shared<cpptui::Vertical>();

// Callback(panggilan ulang);
void dataPelanggan();
void catatMeter();
void tagihan();
void cariFilter();
void analisisPeringkat();
void simpanBacaData();
void keluar();
void homeMenu();
// Pemanggilan tools external
#include "tools.h"

// Buat semuanya bisa pake menu;
cpptui::App menu;
void drawMenu(){
    // Set load themes WARNACOLOR
    // Konfigurasi Palet Warna Formal (Corporate Slate & Steel-Blue)
    cpptui::Theme temaSuiton;
    temaSuiton.background = cpptui::Color(18, 24, 38);           // #121826 Deep Navy-Slate
    temaSuiton.foreground = cpptui::Color(226, 232, 240);        // #E2E8F0 Crisp Off-White
    temaSuiton.panel_bg = cpptui::Color(30, 41, 59);             // #1E293B Elevated Slate
    temaSuiton.panel_fg = cpptui::Color(226, 232, 240);          // #E2E8F0
    temaSuiton.border = cpptui::Color(75, 92, 116);              // #4B5C74 Muted Steel Border
    temaSuiton.border_focus = cpptui::Color(125, 185, 242);      // #7DB9F2 Steel Blue Focus
    temaSuiton.input_bg = cpptui::Color(24, 33, 49);             // #182131 Recessed Slate
    temaSuiton.input_fg = cpptui::Color(241, 245, 249);          // #F1F5F9
    temaSuiton.hover = cpptui::Color(51, 65, 85);                // #334155 Slate Hover
    temaSuiton.selection = cpptui::Color(51, 82, 125);           // #33527D Slate Selection
    temaSuiton.primary = cpptui::Color(125, 185, 242);           // #7DB9F2 Corporate Steel Blue
    temaSuiton.secondary = cpptui::Color(51, 65, 85);            // #334155 Neutral Slate
    temaSuiton.success = cpptui::Color(86, 204, 138);            // #56CC8A Formal Emerald
    temaSuiton.warning = cpptui::Color(240, 192, 85);            // #F0C055 Formal Amber
    temaSuiton.error = cpptui::Color(242, 118, 124);             // #F2767C Formal Coral Red
    temaSuiton.scrollbar_track = cpptui::Color(24, 33, 49);      // #182131
    temaSuiton.scrollbar_thumb = cpptui::Color(75, 92, 116);     // #4B5C74
    temaSuiton.input_placeholder = cpptui::Color(100, 116, 139); // #64748B
    temaSuiton.table_header_bg = temaSuiton.panel_bg;
    temaSuiton.table_header_fg = temaSuiton.foreground;
    temaSuiton.table_header_bg_focus = temaSuiton.border_focus;
    temaSuiton.table_header_fg_focus = temaSuiton.background;
    temaSuiton.menubar_bg = cpptui::Color(24, 33, 49);
    temaSuiton.menubar_fg = temaSuiton.foreground;
    cpptui::Theme::set_theme(temaSuiton);

    // Border Luar(Root)
    auto borderLuar = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
    borderLuar->set_color(cpptui::Color(74, 138, 208));
    borderLuar->set_title("Super App PT. Suiton Segar", cpptui::Alignment::Right);

    // Layout Kiri Kanan
    auto layoutKiriKanan = std::make_shared<cpptui::Horizontal>();
        // Group border kiri
        auto groupBorderKiri = std::make_shared<cpptui::Vertical>();
        groupBorderKiri->fixed_width = 30;
        groupBorderKiri->fixed_height = 0;
        // Border1 Kiri
        auto borderKiri = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
        borderKiri->set_color(cpptui::Color(100, 120, 148));
        borderKiri->set_title("Menu");
        borderKiri->fixed_height = 35;
            // List Menu
            auto listMenu = std::make_shared<cpptui::Vertical>();
            auto menu1 = std::make_shared<cpptui::Button>("1. Data Pelanggan", [](){
                dataPelanggan();
            });
            auto menu2 = std::make_shared<cpptui::Button>("2. Catat Meter", []() {
                catatMeter();
            });
            auto menu3 = std::make_shared<cpptui::Button>("3. Tagihan", []() {
                tagihan();
            });
            auto menu4 = std::make_shared<cpptui::Button>("4. Cari/Filter", []() {
                cariFilter();
            });
            auto menu5 = std::make_shared<cpptui::Button>("5. Analisis/Peringkat", [](){
                analisisPeringkat();
            });
            auto menu6 = std::make_shared<cpptui::Button>("6. Simpan/Baca Data", [](){
                simpanBacaData();
            });
            auto menu7 = std::make_shared<cpptui::Button>("7. Keluar", [](){
                keluar();
            });
            menu7->text_color = cpptui::Color(242, 158, 158);
            menu7->hover_color = cpptui::Color(127, 45, 56);
            menu7->focus_color = cpptui::Color(185, 62, 72);
            // Leftist Menu HAHAHAHA
            menu1->alignment = cpptui::Alignment::Left;
            menu2->alignment = cpptui::Alignment::Left;
            menu3->alignment = cpptui::Alignment::Left;
            menu4->alignment = cpptui::Alignment::Left;
            menu5->alignment = cpptui::Alignment::Left;
            menu6->alignment = cpptui::Alignment::Left;
            menu7->alignment = cpptui::Alignment::Left;
            // Layer Config (Listmenu)
            listMenu->add(menu1);
            listMenu->add(menu2);
            listMenu->add(menu3);
            listMenu->add(menu4);
            listMenu->add(menu5);
            listMenu->add(menu6);
            listMenu->add(menu7);
        // Border Kiri 2 Summary
        auto borderKiri2 = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
        borderKiri2->set_title("Summary");
        borderKiri2->set_color(cpptui::Color(100, 120, 148));
        auto contentBorderKiri2 = std::make_shared<cpptui::Vertical>();
        // Label Tercatat
        labelTercatat->fg_color = cpptui::Color(147, 197, 253);
        // Label Pending 
        labelPending->fg_color = cpptui::Color(147, 197, 253);
        // border kiri 3
        auto borderKiri3 = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
        borderKiri3->set_title("Status");
        borderKiri3->set_color(cpptui::Color(100, 120, 148));
        // Status save data label
        labelStatusSaveData->fg_color = cpptui::Color(240, 192, 85);
        if (statusSaveData) {
            labelStatusSaveData->set_text("[OK] Tersimpan");
            labelStatusSaveData->fg_color = cpptui::Color(86, 204, 138);
        }
    // Layer Config(Layout KananKiri)
    borderKiri->add(listMenu);
    contentBorderKiri2->add(labelPending);
    contentBorderKiri2->add(labelTercatat);
    borderKiri2->add(contentBorderKiri2);
    borderKiri3->add(labelStatusSaveData);
    groupBorderKiri->add(borderKiri);
    groupBorderKiri->add(borderKiri2);
    groupBorderKiri->add(borderKiri3);
    layoutKiriKanan->add(groupBorderKiri);
    layoutKiriKanan->add(borderKanan);
    // Layer Config(ROot)
    borderLuar->add(layoutKiriKanan);    
    // Executor
    menu.register_exit_key('q');
    menu.register_key(27, []() {
        homeMenu();
    });
    activePage = "";
    homeMenu();
    borderKanan->add(contentKanan);
    menu.run(borderLuar);
}

void dataPelanggan(){
    borderKanan->set_title("Data Pelanggan");
    activePage = "Data Pelanggan";
    contentKanan->clear_children();
    // Box Atas
    auto layoutAtas = std::make_shared<cpptui::Horizontal>();
    layoutAtas->fixed_height = 9;
        // Box 1 (Input Jumlah)
        auto boxBorder1 = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
        boxBorder1->set_title("Masukkan Jumlah", cpptui::Alignment::Left);
        boxBorder1->set_color(cpptui::Color(75, 92, 116));
            // Content boxBorder1
            auto contentBoxBorder1 = std::make_shared<cpptui::Vertical>();
            auto barisInput = std::make_shared<cpptui::Horizontal>();
            barisInput->fixed_height = 1;
            auto labelInputJumlah = std::make_shared<cpptui::Label>("Masukkan Jumlah Data   : ");
            labelInputJumlah->fixed_width = 25;
            labelInputJumlah->fg_color = cpptui::Color(226, 232, 240);
            auto formInputJumlah = std::make_shared<cpptui::NumberInput>(1);
            formInputJumlah->fixed_width = 12;
            formInputJumlah->min_value = 1;
            formInputJumlah->max_value = dataMax - jumlahTotalData;
            formInputJumlah->input_->bg_color = cpptui::Color(24, 33, 49);
            formInputJumlah->input_->fg_color = cpptui::Color(241, 245, 249);
            formInputJumlah->input_->focused_bg_color = cpptui::Color(37, 52, 77);
            formInputJumlah->input_->focused_fg_color = cpptui::Color(255, 255, 255);
            formInputJumlah->input_->cursor_color = cpptui::Color(125, 185, 242);
            formInputJumlah->btn_down->bg_color = cpptui::Color(42, 54, 74);
            formInputJumlah->btn_down->hover_color = cpptui::Color(62, 78, 104);
            formInputJumlah->btn_down->focus_color = cpptui::Color(125, 185, 242);
            formInputJumlah->btn_up->bg_color = cpptui::Color(42, 54, 74);
            formInputJumlah->btn_up->hover_color = cpptui::Color(62, 78, 104);
            formInputJumlah->btn_up->focus_color = cpptui::Color(125, 185, 242);
            auto buttonInputJumlah = std::make_shared<cpptui::Button>("Confirm");
            buttonInputJumlah->fixed_height = 1;
            buttonInputJumlah->bg_color = cpptui::Color(38, 78, 134);
            buttonInputJumlah->hover_color = cpptui::Color(52, 102, 170);
            buttonInputJumlah->focus_color = cpptui::Color(125, 185, 242);
            auto paraInputJumlah = std::make_shared<cpptui::Paragraph>("Masukkan Banyak Jumlah Data Pelanggan yang Ingin Dibuat");
            paraInputJumlah->fixed_width = 33;
            paraInputJumlah->word_wrap = true;
            paraInputJumlah->fg_color = cpptui::Color(148, 163, 184);
        // Box 2 (Status pelanggan);
        auto boxBorder2 = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
        boxBorder2->set_title("Summary Data Pelanggan", cpptui::Alignment::Left);
        boxBorder2->set_color(cpptui::Color(75, 92, 116));
            // Content BoxBorder2
            auto contentBoxBorder2 = std::make_shared<cpptui::Vertical>();
            auto totalStatusPengguna = std::make_shared<cpptui::Label>("[i] Total Data Pengguna : " + std::to_string(jumlahTotalData));
            totalStatusPengguna->fg_color = cpptui::Color(226, 232, 240);
            auto ongoingDataStatusPengguna = std::make_shared<cpptui::Label>("[i] Total Data Ongoing : " + std::to_string(jumlahTotalDataOngoing));
            ongoingDataStatusPengguna->fg_color = cpptui::Color(147, 197, 253);
            // system pewarnaan status ruang
            int freeSpace = dataMax - jumlahTotalData;
                // BAR space free // Progress Bar 
                auto borderFreeSpaceBar = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
                borderFreeSpaceBar->set_title("Kouta", cpptui::Alignment::Left);
                borderFreeSpaceBar->set_color(cpptui::Color(75, 92, 116));
                borderFreeSpaceBar->fixed_height = 3;
                auto contentBorderFreeSpaceBar = std::make_shared<cpptui::Vertical>();
                auto freeSpaceBar = std::make_shared<cpptui::ProgressBar>();
                freeSpaceBar->value = static_cast<float>(freeSpace) / static_cast<float>(dataMax);
                freeSpaceBar->show_text = false;
                freeSpaceBar->fixed_height = 1;
                freeSpaceBar->char_filled = "|";
                freeSpaceBar->char_empty = ":";
                freeSpaceBar->empty_color = cpptui::Color(51, 65, 85);
                // Layout Config Bar
                contentBorderFreeSpaceBar->add(freeSpaceBar);
                borderFreeSpaceBar->add(contentBorderFreeSpaceBar);
            auto sisaStatusPengguna = std::make_shared<cpptui::Label>("[!] Sisa Ruang Pengguna : " + std::to_string(freeSpace));
            if (freeSpace < 333) {
                sisaStatusPengguna->fg_color = cpptui::Color(242, 118, 124);
                freeSpaceBar->color = cpptui::Color(218, 92, 98);
            }else if (freeSpace < 667) {
                sisaStatusPengguna->fg_color = cpptui::Color(240, 192, 85);
                freeSpaceBar->color = cpptui::Color(224, 172, 68);
            }else {
                sisaStatusPengguna->fg_color = cpptui::Color(86, 204, 138);
                freeSpaceBar->color = cpptui::Color(72, 187, 120);
            }
                // Layout Untuk Keterangan
                auto layoutKeterangan = std::make_shared<cpptui::Horizontal>();
                auto Keterangan1 = std::make_shared<cpptui::Label>("[!] Banyak");
                Keterangan1->fg_color = cpptui::Color(86, 204, 138);
                auto Keterangan2 = std::make_shared<cpptui::Label>("[!] Lumayan");
                Keterangan2->fg_color = cpptui::Color(240, 192, 85);
                auto Keterangan3 = std::make_shared<cpptui::Label>("[!] Sedikit");
                Keterangan3->fg_color = cpptui::Color(242, 118, 124);
                // Layout Config Keterangan;
                layoutKeterangan->add(Keterangan1);
                layoutKeterangan->add(Keterangan2);
                layoutKeterangan->add(Keterangan3);
        // Box 3 (Box Workpsace buat nambahin user);
        auto boxBorder3 = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
        boxBorder3->set_title("Input Data Pelanggan");
        boxBorder3->set_color(cpptui::Color(75, 92, 116));
        // Instruction
        auto centeredInstruction = std::make_shared<cpptui::Align>(cpptui::Align::H::Center, cpptui::Align::V::Center);
        centeredInstruction->fixed_height = 24;
        auto contentInstruction = std::make_shared<cpptui::Vertical>();
        contentInstruction->fixed_width = 74;
        contentInstruction->fixed_height = 6;
        auto judulInstruction = std::make_shared<cpptui::Label>("Panduan Input Pelanggan");
        judulInstruction->fg_color = cpptui::Color(147, 197, 253);
        auto textInstruction = std::make_shared<cpptui::Paragraph>(
            "Untuk mulai menambahkan data baru, atur jumlah pelanggan yang ingin dibuat pada kotak "
            "Masukkan Jumlah di bagian kiri atas lalu tekan tombol Confirm. Setelah kartu formulir muncul "
            "di area ini, lengkapi kolom Nama Lengkap dan Lokasi pada masing-masing kartu, kemudian tekan "
            "tombol Simpan Data di bagian bawah untuk menyimpannya ke dalam sistem."
        );
        textInstruction->word_wrap = true;
        textInstruction->fixed_width = 74;
        textInstruction->fixed_height = 5;
        textInstruction->fg_color = cpptui::Color(148, 163, 184);
        // Layout config instruction
        centeredInstruction->add(contentInstruction);
        contentInstruction->add(judulInstruction);
        contentInstruction->add(textInstruction);
            // Scroll nd Content BoxBorder 3
            auto scrollBoxBorder3 = std::make_shared<cpptui::ScrollableVertical>();
            scrollBoxBorder3->scrollbar_track_color = cpptui::Color(24, 33, 49);
            scrollBoxBorder3->scrollbar_thumb_color = cpptui::Color(75, 92, 116);
            auto contentBoxBorder3 = std::make_shared<cpptui::Vertical>();
            // layout config scroll and content boxborder3
            contentBoxBorder3->add(centeredInstruction);
            scrollBoxBorder3->add(contentBoxBorder3);
        // Tombol SImpan Data
        auto simpanDataPelanggan = std::make_shared<cpptui::Button>("Simpan Sebagai Data Pending ->");
        simpanDataPelanggan->bg_color = cpptui::Color(38, 78, 134);
        simpanDataPelanggan->hover_color = cpptui::Color(52, 102, 170);
        simpanDataPelanggan->focus_color = cpptui::Color(125, 185, 242);
    // Function Tombol
    // VECTOR BUAT TAMPUNGAN
    auto generatedIDPelanggan = std::make_shared<std::vector<std::string>>();
    auto namaDataPelanggan = std::make_shared<std::vector<std::shared_ptr<cpptui::Input>>>();
    auto lokasiDataPelanggan = std::make_shared<std::vector<std::shared_ptr<cpptui::Input>>>();
    auto golonganDataPelanggan = std::make_shared<std::vector<std::shared_ptr<cpptui::RadioSet>>>();
    auto targetDataPelanggan = std::make_shared<std::vector<std::shared_ptr<cpptui::NumberInput>>>();
    // Confirm
    buttonInputJumlah->set_on_click([=](){
        // Pengecekan sisa ruang agar tidak collapse
        if (jumlahTotalData >= dataMax) {
            auto dialogError = std::make_shared<cpptui::Dialog>(&menu, cpptui::BorderStyle::Rounded);
            dialogError->set_color(cpptui::Color(218, 92, 98));
            dialogError->set_title(" Error ");
            dialogError->width = 54;
            dialogError->height = 7;
            dialogError->modal = true;
            auto contentDialog = std::make_shared<cpptui::Vertical>();
            auto labelError = std::make_shared<cpptui::Label>("[E] Data Penuh");
            labelError->fg_color = cpptui::Color(242, 118, 124);
            labelError->fixed_height = 3;
            auto centeredButtonTutupError = std::make_shared<cpptui::Align>(cpptui::Align::H::Center, cpptui::Align::V::Center);
            centeredButtonTutupError->fixed_height = 1;
            auto buttonTutupError = std::make_shared<cpptui::Button>("OK", [dialogError](){
                dialogError->close();
            });
            buttonTutupError->fixed_width = 10;
            buttonTutupError->fixed_height = 1;
            buttonTutupError->bg_color = cpptui::Color(42, 54, 74);
            buttonTutupError->hover_color = cpptui::Color(62, 78, 104);
            buttonTutupError->focus_color = cpptui::Color(125, 185, 242);
            // Layout Config
            centeredButtonTutupError->add(buttonTutupError);
            contentDialog->add(labelError);
            contentDialog->add(centeredButtonTutupError);
            dialogError->add(contentDialog);
            dialogError->open();
            return;
        }
        // Clear Memory
        contentBoxBorder3->clear_children();
        generatedIDPelanggan->clear();
        namaDataPelanggan->clear();
        lokasiDataPelanggan->clear();
        golonganDataPelanggan->clear();
        targetDataPelanggan->clear();
        int jumlahPenggunaN = formInputJumlah->get_value();
        for (int i = 0; i < jumlahPenggunaN; i++) {
            int nomorUrutID = jumlahTotalData + i + 1;
            // function GenerateID
            std::string idPelangganBaru = "STN" + std::string(nomorUrutID < 10 ? "00" : (nomorUrutID < 100 ? "0" : "")) + std::to_string(nomorUrutID);
            // container luar
            auto boxFormPelanggan = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
            boxFormPelanggan->fixed_height = 8;
            boxFormPelanggan->set_title("Pelanggan Ke-" + std::to_string(i + 1), cpptui::Alignment::Left);
            boxFormPelanggan->set_color(cpptui::Color(75, 92, 116));
            auto contentBoxFormPelanggan = std::make_shared<cpptui::Vertical>();
                // Isi ID Pelanggan
                auto labelIDPelanggan = std::make_shared<cpptui::Label>("ID Pelanggan        :  " + idPelangganBaru);
                labelIDPelanggan->fixed_width = 30;
                labelIDPelanggan->fixed_height = 1;
                labelIDPelanggan->fg_color = cpptui::Color(147, 197, 253);
                // form nama
                auto barisNamaFormPelanggan = std::make_shared<cpptui::Horizontal>();
                barisNamaFormPelanggan->fixed_height = 1;
                auto labelNamaFormPelanggan = std::make_shared<cpptui::Label>("Nama Pelanggan      : ");
                labelNamaFormPelanggan->fixed_width = 23;
                labelNamaFormPelanggan->fg_color = cpptui::Color(226, 232, 240);
                auto inputNamaFormPelanggan = std::make_shared<cpptui::Input>();
                inputNamaFormPelanggan->fixed_width = 47;
                inputNamaFormPelanggan->placeholder = "Nama lengkap sesuai KTP";
                inputNamaFormPelanggan->bg_color = cpptui::Color(24, 33, 49);
                inputNamaFormPelanggan->fg_color = cpptui::Color(241, 245, 249);
                inputNamaFormPelanggan->focused_bg_color = cpptui::Color(37, 52, 77);
                inputNamaFormPelanggan->focused_fg_color = cpptui::Color(255, 255, 255);
                inputNamaFormPelanggan->placeholder_color = cpptui::Color(100, 116, 139);
                inputNamaFormPelanggan->cursor_color = cpptui::Color(125, 185, 242);
                // form Lokasi;
                auto barisLokasiFormPelanggan = std::make_shared<cpptui::Horizontal>();
                barisLokasiFormPelanggan->fixed_height = 1;
                auto labelLokasiFormPelanggan = std::make_shared<cpptui::Label>("Lokasi Pelanggan    : ");
                labelLokasiFormPelanggan->fixed_width = 23;
                labelLokasiFormPelanggan->fg_color = cpptui::Color(226, 232, 240);
                auto inputLokasiFormPelanggan = std::make_shared<cpptui::Input>();
                inputLokasiFormPelanggan->placeholder = "Alamat Pelanggan";
                inputLokasiFormPelanggan->fixed_width = 47;
                inputLokasiFormPelanggan->bg_color = cpptui::Color(24, 33, 49);
                inputLokasiFormPelanggan->fg_color = cpptui::Color(241, 245, 249);
                inputLokasiFormPelanggan->focused_bg_color = cpptui::Color(37, 52, 77);
                inputLokasiFormPelanggan->focused_fg_color = cpptui::Color(255, 255, 255);
                inputLokasiFormPelanggan->placeholder_color = cpptui::Color(100, 116, 139);
                inputLokasiFormPelanggan->cursor_color = cpptui::Color(125, 185, 242);
                // form golongan
                auto barisGolonganFormPelanggan = std::make_shared<cpptui::Horizontal>();
                barisGolonganFormPelanggan->fixed_height = 1;
                auto labelGolonganFormPelanggan = std::make_shared<cpptui::Label>("Golongan Pelanggan  :");
                labelGolonganFormPelanggan->fixed_width = 23;
                labelGolonganFormPelanggan->fg_color = cpptui::Color(226, 232, 240);
                auto radioGolonganFormPelanggan = std::make_shared<cpptui::RadioSet>();
                radioGolonganFormPelanggan->set_options({
                    "Rumah Tangga",
                    "Usaha/Niaga",
                    "Industri"
                });
                radioGolonganFormPelanggan->horizontal = true;
                radioGolonganFormPelanggan->selected_index = 0;
                radioGolonganFormPelanggan->fixed_width = 48;
                radioGolonganFormPelanggan->bg_color = cpptui::Color(18, 24, 38);
                radioGolonganFormPelanggan->fg_color = cpptui::Color(203, 213, 225);
                // Target Bulanan
                auto barisTargetFormPelanggan = std::make_shared<cpptui::Horizontal>();
                barisTargetFormPelanggan->fixed_height = 1;
                auto labelTargetFormPelanggan = std::make_shared<cpptui::Label>("Target Bulanan      : ");
                labelTargetFormPelanggan->fixed_width = 23;
                labelTargetFormPelanggan->fg_color = cpptui::Color(226, 232, 240);
                auto inputTargetFormPelanggan = std::make_shared<cpptui::NumberInput>(15);
                inputTargetFormPelanggan->min_value = 1;
                inputTargetFormPelanggan->max_value = 9999;
                inputTargetFormPelanggan->fixed_width = 15;
                inputTargetFormPelanggan->input_->bg_color = cpptui::Color(24, 33, 49);
                inputTargetFormPelanggan->input_->fg_color = cpptui::Color(241, 245, 249);
                inputTargetFormPelanggan->input_->focused_bg_color = cpptui::Color(37, 52, 77);
                inputTargetFormPelanggan->input_->focused_fg_color = cpptui::Color(255, 255, 255);
                inputTargetFormPelanggan->input_->cursor_color = cpptui::Color(125, 185, 242);
                inputTargetFormPelanggan->btn_down->bg_color = cpptui::Color(42, 54, 74);
                inputTargetFormPelanggan->btn_down->hover_color = cpptui::Color(62, 78, 104);
                inputTargetFormPelanggan->btn_down->focus_color = cpptui::Color(125, 185, 242);
                inputTargetFormPelanggan->btn_up->bg_color = cpptui::Color(42, 54, 74);
                inputTargetFormPelanggan->btn_up->hover_color = cpptui::Color(62, 78, 104);
                inputTargetFormPelanggan->btn_up->focus_color = cpptui::Color(125, 185, 242);
                auto paraTargetFormPelanggan = std::make_shared<cpptui::Paragraph>("  m³/bulan");
                paraTargetFormPelanggan->fg_color = cpptui::Color(148, 163, 184);
                    // Perubahan Value sesuai golongan radio;
                    radioGolonganFormPelanggan->on_change = [inputTargetFormPelanggan](int valueRadio){
                        switch (valueRadio) {
                            case 0:
                                inputTargetFormPelanggan->set_value(15); 
                                break;
                            case 1:
                                inputTargetFormPelanggan->set_value(30);
                                break;
                            case 2:
                                inputTargetFormPelanggan->set_value(50);
                                break;
                        }
                    };
            // Indekx Data buat simpenan ke vector wadah;
            generatedIDPelanggan->push_back(idPelangganBaru);
            namaDataPelanggan->push_back(inputNamaFormPelanggan);
            lokasiDataPelanggan->push_back(inputLokasiFormPelanggan);
            golonganDataPelanggan->push_back(radioGolonganFormPelanggan);
            targetDataPelanggan->push_back(inputTargetFormPelanggan);
            // Layout Config input data pelanggan
            // ID
            contentBoxFormPelanggan->add(labelIDPelanggan);
            // Nama
            barisNamaFormPelanggan->add(labelNamaFormPelanggan);
            barisNamaFormPelanggan->add(inputNamaFormPelanggan);
            // Lokasi
            barisLokasiFormPelanggan->add(labelLokasiFormPelanggan);
            barisLokasiFormPelanggan->add(inputLokasiFormPelanggan);
            // Radio
            barisGolonganFormPelanggan->add(labelGolonganFormPelanggan);
            barisGolonganFormPelanggan->add(radioGolonganFormPelanggan);
            // Target bulanan input
            barisTargetFormPelanggan->add(labelTargetFormPelanggan);
            barisTargetFormPelanggan->add(inputTargetFormPelanggan);
            barisTargetFormPelanggan->add(paraTargetFormPelanggan);
            // tinggal display
            contentBoxFormPelanggan->add(barisNamaFormPelanggan);
            contentBoxFormPelanggan->add(barisLokasiFormPelanggan);
            contentBoxFormPelanggan->add(barisGolonganFormPelanggan);
            contentBoxFormPelanggan->add(barisTargetFormPelanggan);
            boxFormPelanggan->add(contentBoxFormPelanggan);
            contentBoxBorder3->fixed_height = jumlahPenggunaN * 9;
            contentBoxBorder3->add(boxFormPelanggan);
        }
    });
    // Simpan Data
    simpanDataPelanggan->set_on_click([=]() {
        // Pengecekan Konfirmasi jika belum pencet konform
        if (generatedIDPelanggan->empty()) {
            auto dialogError = std::make_shared<cpptui::Dialog>(&menu, cpptui::BorderStyle::Rounded);
            dialogError->set_color(cpptui::Color(218, 92, 98));
            dialogError->set_title(" Error ");
            dialogError->width = 54;
            dialogError->height = 7;
            dialogError->modal = true;
            auto contentDialog = std::make_shared<cpptui::Vertical>();
            auto labelError = std::make_shared<cpptui::Label>("[E] Tidak Ada Data Pelanggan yang Dapat Disimpan!");
            labelError->fg_color = cpptui::Color(242, 118, 124);
            labelError->fixed_height = 3;
            auto centeredButtonTutupError = std::make_shared<cpptui::Align>(cpptui::Align::H::Center, cpptui::Align::V::Center);
            centeredButtonTutupError->fixed_height = 1;
            auto buttonTutupError = std::make_shared<cpptui::Button>("OK", [dialogError](){
                dialogError->close();
            });
            buttonTutupError->fixed_width = 10;
            buttonTutupError->fixed_height = 1;
            buttonTutupError->bg_color = cpptui::Color(42, 54, 74);
            buttonTutupError->hover_color = cpptui::Color(62, 78, 104);
            buttonTutupError->focus_color = cpptui::Color(125, 185, 242);
            // Layout Config
            centeredButtonTutupError->add(buttonTutupError);
            contentDialog->add(labelError);
            contentDialog->add(centeredButtonTutupError);
            dialogError->add(contentDialog);
            dialogError->open();
            return;
        }
        size_t totalForm = std::min({
            generatedIDPelanggan->size(),
            namaDataPelanggan->size(),
            lokasiDataPelanggan->size(),
            golonganDataPelanggan->size(),
            targetDataPelanggan->size()
        });
        for (size_t i= 0; i < totalForm; i++) {
            // Buat pengecekan input target biar gabisa kosongan;
            if ((*namaDataPelanggan)[i]->get_value().empty() || (*lokasiDataPelanggan)[i]->get_value().empty()){
                auto dialogError = std::make_shared<cpptui::Dialog>(&menu, cpptui::BorderStyle::Rounded);
                dialogError->set_color(cpptui::Color(218, 92, 98));
                dialogError->set_title(" Error ");
                dialogError->fg_color = cpptui::Color(242, 118, 124);
                dialogError->width = 54;
                dialogError->height = 7;
                dialogError->modal = true;
                auto contentDialog = std::make_shared<cpptui::Vertical>();
                auto labelError = std::make_shared<cpptui::Label>("[E] Gagal Menyimpan: Pastikan semua kolom terisi!");
                labelError->fg_color = cpptui::Color(242, 118, 124);
                labelError->fixed_height = 3;
                auto centeredButtonTutupError = std::make_shared<cpptui::Align>(cpptui::Align::H::Center, cpptui::Align::V::Center);
                centeredButtonTutupError->fixed_height = 1;
                auto buttonTutupError = std::make_shared<cpptui::Button>("OK", [dialogError](){
                    dialogError->close();
                });
                buttonTutupError->fixed_width = 10;
                buttonTutupError->fixed_height = 1;
                buttonTutupError->bg_color = cpptui::Color(42, 54, 74);
                buttonTutupError->hover_color = cpptui::Color(62, 78, 104);
                buttonTutupError->focus_color = cpptui::Color(125, 185, 242);
                // Layout Config
                centeredButtonTutupError->add(buttonTutupError);
                contentDialog->add(labelError);
                contentDialog->add(centeredButtonTutupError);
                dialogError->add(contentDialog);
                dialogError->open();
                return;
            }
        }
        // Pengecekan sisa ruang agar tidak collapse
        if (jumlahTotalData >= dataMax) {
            auto dialogError = std::make_shared<cpptui::Dialog>(&menu, cpptui::BorderStyle::Rounded);
            dialogError->set_color(cpptui::Color(218, 92, 98));
            dialogError->set_title(" Error ");
            dialogError->width = 54;
            dialogError->height = 7;
            dialogError->modal = true;
            auto contentDialog = std::make_shared<cpptui::Vertical>();
            auto labelError = std::make_shared<cpptui::Label>("[E] Data Penuh");
            labelError->fg_color = cpptui::Color(242, 118, 124);
            labelError->fixed_height = 3;
            auto centeredButtonTutupError = std::make_shared<cpptui::Align>(cpptui::Align::H::Center, cpptui::Align::V::Center);
            centeredButtonTutupError->fixed_height = 1;
            auto buttonTutupError = std::make_shared<cpptui::Button>("OK", [dialogError](){
                dialogError->close();
            });
            buttonTutupError->fixed_width = 10;
            buttonTutupError->fixed_height = 1;
            buttonTutupError->bg_color = cpptui::Color(42, 54, 74);
            buttonTutupError->hover_color = cpptui::Color(62, 78, 104);
            buttonTutupError->focus_color = cpptui::Color(125, 185, 242);
            // Layout Config
            centeredButtonTutupError->add(buttonTutupError);
            contentDialog->add(labelError);
            contentDialog->add(centeredButtonTutupError);
            dialogError->add(contentDialog);
            dialogError->open();
            return;
        }
        // Menyimpan Data beneran
        for(int i = 0; i < totalForm; i++){
            dataUserPelanggan[jumlahTotalData].ID = (*generatedIDPelanggan)[i];
            dataUserPelanggan[jumlahTotalData].NAMA = (*namaDataPelanggan)[i]->get_value();
            dataUserPelanggan[jumlahTotalData].LOKASI = (*lokasiDataPelanggan)[i]->get_value();
            dataUserPelanggan[jumlahTotalData].GOLONGAN = (*golonganDataPelanggan)[i]->selected_index + 1;
            dataUserPelanggan[jumlahTotalData].TARGETBULANAN = static_cast<double>((*targetDataPelanggan)[i]->get_value());
            dataUserPelanggan[jumlahTotalData].METERTERAKHIR = 0.0; // Start awal karena kan user baru yekan;
            // Update counter data dan buat stuff status
            statusSaveData = false;
            jumlahTotalData++;
            jumlahTotalDataOngoing++;
        }
        int freeSpace = dataMax - jumlahTotalData;
        // Update status contentboxborder2
        totalStatusPengguna->set_text("[i] Total Data Pengguna :" + std::to_string(jumlahTotalData));
        ongoingDataStatusPengguna->set_text("[i] Total Data Ongoing : " + std::to_string(jumlahTotalDataOngoing));
        sisaStatusPengguna->set_text("[!] Sisa Ruang Pengguna : " + std::to_string(freeSpace));
        freeSpaceBar->value = static_cast<float>(freeSpace) / static_cast<float>(dataMax);
        if (freeSpace < 333) {
            sisaStatusPengguna->fg_color = cpptui::Color(242, 118, 124);
            freeSpaceBar->color = cpptui::Color(218, 92, 98);
        }else if (freeSpace < 667) {
            sisaStatusPengguna->fg_color = cpptui::Color(240, 192, 85);
            freeSpaceBar->color = cpptui::Color(224, 172, 68);
        }else {
            sisaStatusPengguna->fg_color = cpptui::Color(86, 204, 138);
            freeSpaceBar->color = cpptui::Color(72, 187, 120);
        }
        // berhasil; clear;
        generatedIDPelanggan->clear();
        namaDataPelanggan->clear();
        lokasiDataPelanggan->clear();
        contentBoxBorder3->clear_children();
        refreshSidebarSummary();
        // Update summary menu
        auto dialogSukses = std::make_shared<cpptui::Dialog>(&menu, cpptui::BorderStyle::Rounded);
        dialogSukses->set_color(cpptui::Color(72, 187, 120));
        dialogSukses->set_title(" Sukses ");
        dialogSukses->width = 54;
        dialogSukses->height = 7;
        dialogSukses->modal = true;
        auto contentDialog = std::make_shared<cpptui::Vertical>();
        auto labelSukses = std::make_shared<cpptui::Label>("[i] Berhasil Menyimpan Data!");
        labelSukses->fg_color = cpptui::Color(86, 204, 138);
        labelSukses->fixed_height = 3;
        auto centeredButtonTutupSukses = std::make_shared<cpptui::Align>(cpptui::Align::H::Center, cpptui::Align::V::Center);
        centeredButtonTutupSukses->fixed_height = 1;
        auto buttonTutupSukses = std::make_shared<cpptui::Button>("OK", [dialogSukses](){
            dialogSukses->close();
        });
        buttonTutupSukses->fixed_width = 10;
        buttonTutupSukses->fixed_height = 1;
        buttonTutupSukses->bg_color = cpptui::Color(42, 54, 74);
        buttonTutupSukses->hover_color = cpptui::Color(62, 78, 104);
        buttonTutupSukses->focus_color = cpptui::Color(125, 185, 242);
        // Layout Config Dialog Suskes
        centeredButtonTutupSukses->add(buttonTutupSukses);
        contentDialog->add(labelSukses);
        contentDialog->add(centeredButtonTutupSukses);
        dialogSukses->add(contentDialog);
        dialogSukses->open();
    });
    // Layout Config Box Atas
    // Boxborder 1;'
    barisInput->add(labelInputJumlah);
    barisInput->add(formInputJumlah);
    contentBoxBorder1->add(barisInput);
    contentBoxBorder1->add(paraInputJumlah);
    contentBoxBorder1->add(buttonInputJumlah);
    boxBorder1->add(contentBoxBorder1);
    // Boxborder 2
    contentBoxBorder2->add(totalStatusPengguna);
    contentBoxBorder2->add(ongoingDataStatusPengguna);
    contentBoxBorder2->add(sisaStatusPengguna);
    contentBoxBorder2->add(borderFreeSpaceBar);
    contentBoxBorder2->add(layoutKeterangan);
    boxBorder2->add(contentBoxBorder2);
    // Boxborder 3
    boxBorder3->add(scrollBoxBorder3);
    layoutAtas->add(boxBorder1);
    layoutAtas->add(boxBorder2);
    contentKanan->add(layoutAtas);
    contentKanan->add(boxBorder3);
    contentKanan->add(simpanDataPelanggan);
}

void catatMeter(){
    borderKanan->set_title("Catat Meter");
    activePage = "Catat Meter";
    contentKanan->clear_children();
    static int selectedCardIndex = -1; // Buat Pemilihan cartu nanti
    int selectedIndexHistory = -1; // buat ngecek apakah data sudah di save atau belum
    // Bagian Atas
    auto layoutAtasCatatMeter = std::make_shared<cpptui::Horizontal>();
    layoutAtasCatatMeter->fixed_height = 16;
        // Box Kiri Catat Pelanggan;
        auto boxBorderKiriCatatMeterAtas = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
        boxBorderKiriCatatMeterAtas->set_title("Input Catatan",cpptui::Alignment::Left);
        auto contentBoxBorderKiriCatatMeterAtas = std::make_shared<cpptui::Vertical>();
        // Box kanan catat pelangnga reveiw
        // Box Kanan Preview Tagihan
        auto boxBorderKananCatatMeterAtas = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
        boxBorderKananCatatMeterAtas->set_title("Preview Tagihan");
        // boxBorderKananCatatMeterAtas->set_color(cpptui::Color(104, 144, 192));
        if(selectedCardIndex < 0 || selectedCardIndex >= jumlahTotalData){
            auto centeredInstruction = std::make_shared<cpptui::Align>(cpptui::Align::H::Center, cpptui::Align::V::Center);
            auto barisanInstruction = std::make_shared<cpptui::Vertical>();
            barisanInstruction->fixed_width = 45;
            barisanInstruction->fixed_height = 5;
            auto labelInstructionCatatMeter = std::make_shared<cpptui::Label>("Panduan Catat Meter");
            labelInstructionCatatMeter->fixed_height = 1;
            labelInstructionCatatMeter->fg_color = cpptui::Color(147, 197, 253);
            auto paraInstructionCatatMeter = std::make_shared<cpptui::Paragraph>(
                "Catat meter pelanggan, dengan rentang periode bulanan(1-12) untuk pencatatan meteran akhir. Silahkan pilih Data Pelanggan yang ingin di Catat"
                );
            paraInstructionCatatMeter->fixed_width = 45;
            paraInstructionCatatMeter->fixed_height = 4;
            paraInstructionCatatMeter->word_wrap = true;
            // Layout Config pengecekan instruction aktif atau tidak
            barisanInstruction->add(labelInstructionCatatMeter);
            barisanInstruction->add(paraInstructionCatatMeter);
            centeredInstruction->add(barisanInstruction);
            contentBoxBorderKiriCatatMeterAtas->add(centeredInstruction);
        } else {
            // Isian catat meter yang lagi dipilih;
            auto boxBorderSelectedCardDataPelanggan = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
            boxBorderSelectedCardDataPelanggan->set_color(cpptui::Color(125, 185, 242));
            boxBorderSelectedCardDataPelanggan->set_title(" Form Catat Air [" + dataUserPelanggan[selectedCardIndex].ID + "] ",cpptui::Alignment::Left);
            auto contentBoxBorderSelectedCardDataPelanggan = std::make_shared<cpptui::Vertical>();
            auto labelPelangganSelectedCardDataPelanggan = std::make_shared<cpptui::Label>("Pelanggan    : " + dataUserPelanggan[selectedCardIndex].ID + " - " + dataUserPelanggan[selectedCardIndex].NAMA);
            labelPelangganSelectedCardDataPelanggan->fixed_height = 1;
            auto labelLokasiSelectedCardDataPelanggan = std::make_shared<cpptui::Label>("Lokasi       : " + dataUserPelanggan[selectedCardIndex].LOKASI);
            labelLokasiSelectedCardDataPelanggan->fixed_height = 1;
            auto labelGolonganSelectedCardDataPelanggan = std::make_shared<cpptui::Static>("");
            cpptui::StyledText kategoriGolongan;
            kategoriGolongan.add("Golongan     : Gol. " + std::to_string(dataUserPelanggan[selectedCardIndex].GOLONGAN));
            switch (dataUserPelanggan[selectedCardIndex].GOLONGAN) {
                case 1:
                    kategoriGolongan.colored_bold(" (Rumah Tangga)", cpptui::Color(125, 185, 242));
                    break;
                case 2:
                    kategoriGolongan.colored_bold(" (Usaha/Niaga)", cpptui::Color(125, 185, 242));
                    break;
                case 3:
                    kategoriGolongan.colored_bold(" (Industri)", cpptui::Color(125, 185, 242));
                    break;
            }
            labelGolonganSelectedCardDataPelanggan->set_text(kategoriGolongan);
            labelGolonganSelectedCardDataPelanggan->fixed_height = 1;
            // Algoritma pencocokan riwayat
            for (int j = jumlahTotalPencatatanData - 1; j>=0; j--) {
                if (dataPencatatan[j].PELANGGANID == dataUserPelanggan[selectedCardIndex].ID) {
                    selectedIndexHistory = j;
                    break;
                }
            }
            // Meter Awal Info
            cpptui::StyledText infoMeterAwal;
            infoMeterAwal.add("Meter Awal   : " + std::format("{:.2f}", dataUserPelanggan[selectedCardIndex].METERTERAKHIR) + " m³");
            if (selectedIndexHistory >= 0) {
                infoMeterAwal.add(" ").colored_bold("(Dari Bulan Ke-" + std::to_string(dataPencatatan[selectedIndexHistory].PERIODE) + ")", cpptui::Color(125, 185, 242));
            } else {
                infoMeterAwal.add(" ").colored_bold("(Belum ada catatan)", cpptui::Color(240, 192, 85));
            }
            auto labelMeterAwalSelectedCardDataPelanggan = std::make_shared<cpptui::Static>(infoMeterAwal);
            labelMeterAwalSelectedCardDataPelanggan->fixed_height=1;
            auto labelTargetSelectedCardDataPelanggan = std::make_shared<cpptui::Label>("Target       : " + std::format("{:.2f}", dataUserPelanggan[selectedCardIndex].TARGETBULANAN) + " m³/bulan");
            labelTargetSelectedCardDataPelanggan->fixed_height = 2;
            // Form Input Catatan
            // Baris Input bulan
            auto barisInputBulanSelectedCardDataPelanggan = std::make_shared<cpptui::Horizontal>();
            barisInputBulanSelectedCardDataPelanggan->fixed_height=1;
                auto labelInputBulanSelectedCardDataPelanggan = std::make_shared<cpptui::Label>("Pencatatan Bulan ke : ");
                labelInputBulanSelectedCardDataPelanggan->fixed_width = 24;
                // Pengecekan rentang periode agar terkunci
                int periodeSekarang = 1;
                if (selectedIndexHistory >= 0) {
                    int periodeTerakhir = dataPencatatan[selectedIndexHistory].PERIODE;
                    periodeSekarang = (periodeTerakhir % 12) + 1;
                }
                auto labelPeriodeBulanSelectedCardDataPelanggan = std::make_shared<cpptui::Label>(std::to_string(periodeSekarang));
                labelPeriodeBulanSelectedCardDataPelanggan->fixed_width = 3;
                auto labelNamaBulanSelectedCardDataPelanggan = std::make_shared<cpptui::Label>("");
                    switch (periodeSekarang) {
                        case 1:  labelNamaBulanSelectedCardDataPelanggan->set_text(" (Jan)"); break;
                        case 2:  labelNamaBulanSelectedCardDataPelanggan->set_text(" (Feb)"); break;
                        case 3:  labelNamaBulanSelectedCardDataPelanggan->set_text(" (Mar)"); break;
                        case 4:  labelNamaBulanSelectedCardDataPelanggan->set_text(" (Apr)"); break;
                        case 5:  labelNamaBulanSelectedCardDataPelanggan->set_text(" (Mei)"); break;
                        case 6:  labelNamaBulanSelectedCardDataPelanggan->set_text(" (Jun)"); break;
                        case 7:  labelNamaBulanSelectedCardDataPelanggan->set_text(" (Jul)"); break;
                        case 8:  labelNamaBulanSelectedCardDataPelanggan->set_text(" (Agu)"); break;
                        case 9:  labelNamaBulanSelectedCardDataPelanggan->set_text(" (Sep)"); break;
                        case 10: labelNamaBulanSelectedCardDataPelanggan->set_text(" (Okt)"); break;
                        case 11: labelNamaBulanSelectedCardDataPelanggan->set_text(" (Nov)"); break;
                        case 12: labelNamaBulanSelectedCardDataPelanggan->set_text(" (Des)"); break;
                        default: labelNamaBulanSelectedCardDataPelanggan->set_text("");       break;
                    }
            // Input form catat meter terakhir
            auto barisInputCatatMeterTerakhirSelectedCardDataPelanggan = std::make_shared<cpptui::Horizontal>();
            barisInputCatatMeterTerakhirSelectedCardDataPelanggan->fixed_height =1;
            auto labelInputCatatMeterTerakhirSelectedCardDataPelanggan = std::make_shared<cpptui::Label>("Meter Akhir(m³)     : ");
            labelInputCatatMeterTerakhirSelectedCardDataPelanggan->fixed_width = 24;
            auto inputCatatMeterTerakhirSelectedCardDataPelanggan = std::make_shared<cpptui::NumberInput>(dataUserPelanggan[selectedCardIndex].METERTERAKHIR);
            inputCatatMeterTerakhirSelectedCardDataPelanggan->min_value = dataUserPelanggan[selectedCardIndex].METERTERAKHIR;
            inputCatatMeterTerakhirSelectedCardDataPelanggan->max_value = 100000;
            inputCatatMeterTerakhirSelectedCardDataPelanggan->fixed_width = 20;
            // Tombol Simpan catatan dan cancel
            auto barisTombolBoxBorderSelectedCardData = std::make_shared<cpptui::Horizontal>();
            barisTombolBoxBorderSelectedCardData->fixed_height=1;
                // Cancel selected catatan
                auto buttonCancelSelectedCardDataPelanggan = std::make_shared<cpptui::Button>("Cancel");
                buttonCancelSelectedCardDataPelanggan->hover_color = cpptui::Color(127,45,56);
                buttonCancelSelectedCardDataPelanggan->focus_color = cpptui::Color(185,62,72);
                buttonCancelSelectedCardDataPelanggan->set_on_click([=](){
                    selectedCardIndex = -1;
                    catatMeter();
                });
                    // Spacer
                    auto spacerButtonSelectedCardDataPelanggan = std::make_shared<cpptui::Label>("");
                    spacerButtonSelectedCardDataPelanggan->fixed_width = 5;
                // simpan selected data
                auto buttonSimpanSelectedCardDataPelanggan = std::make_shared<cpptui::Button>("Simpan ->");
                buttonSimpanSelectedCardDataPelanggan->bg_color = cpptui::Color(38, 78, 134);
                buttonSimpanSelectedCardDataPelanggan->text_color = cpptui::Color(86, 204, 138);
                buttonSimpanSelectedCardDataPelanggan->hover_color = cpptui::Color(86, 204, 138);
                buttonSimpanSelectedCardDataPelanggan->focus_color = cpptui::Color(86, 204, 138);
                buttonSimpanSelectedCardDataPelanggan->set_on_click([=](){
                    double meterAwal = dataUserPelanggan[selectedCardIndex].METERTERAKHIR;
                    double meterAkhir = static_cast<double>(inputCatatMeterTerakhirSelectedCardDataPelanggan->get_value());
                    if (meterAkhir < meterAwal || jumlahTotalPencatatanData >= maxDataPencatatan) {
                        auto dialogError = std::make_shared<cpptui::Dialog>(&menu, cpptui::BorderStyle::Rounded);
                        dialogError->set_color(cpptui::Color(218, 92, 98));
                        dialogError->set_title(" Error ");
                        dialogError->width = 54;
                        dialogError->height = 7;
                        dialogError->modal = true;
                        auto contentDialog = std::make_shared<cpptui::Vertical>();
                        auto labelError = std::make_shared<cpptui::Label>("[E] Error Code 001");
                        labelError->fg_color = cpptui::Color(242, 118, 124);
                        labelError->fixed_height = 3;
                        auto centeredButtonTutupError = std::make_shared<cpptui::Align>(cpptui::Align::H::Center, cpptui::Align::V::Center);
                        centeredButtonTutupError->fixed_height = 1;
                        auto buttonTutupError = std::make_shared<cpptui::Button>("OK", [dialogError](){
                            dialogError->close();
                        });
                        buttonTutupError->fixed_width = 10;
                        buttonTutupError->fixed_height = 1;
                        buttonTutupError->bg_color = cpptui::Color(42, 54, 74);
                        buttonTutupError->hover_color = cpptui::Color(62, 78, 104);
                        buttonTutupError->focus_color = cpptui::Color(125, 185, 242);
                        // Layout Config
                        centeredButtonTutupError->add(buttonTutupError);
                        contentDialog->add(labelError);
                        contentDialog->add(centeredButtonTutupError);
                        dialogError->add(contentDialog);
                        dialogError->open();
                    }
                    // Verifikasi data yang sudah di catat
                    bool registeredData = false;
                    for(int j = 0;j < jumlahTotalPencatatanData; j++){
                        if(dataPencatatan[j].PELANGGANID == dataUserPelanggan[selectedCardIndex].ID ){
                            registeredData = true;
                            break;
                        }
                    }
                    // Penghitungan pemakaian meter
                    double pemakaianMeter = meterAkhir - meterAwal;
                    double tarif1,tarif2,tarif3,admin;
                    // System Tarif
                    switch (dataUserPelanggan[selectedCardIndex].GOLONGAN) {
                        case 1:
                            tarif1 = 2000.0,
                            tarif2 = 3000.0,
                            tarif3 = 5000.0,
                            admin = 10000.0;
                            break;
                        case 2:
                            tarif1 = 3000.0,
                            tarif2 = 4500.0,
                            tarif3 = 6500.0,
                            admin = 15000.0;
                            break;
                        case 3:
                            tarif1 = 4500.0,
                            tarif2 = 6000.0,
                            tarif3 = 8500.0,
                            admin = 25000.0;
                            break;
                    }
                    // blok
                    // Blok pemakaian
                    double blok1 = std::min(pemakaianMeter, 10.0);
                    double blok2 = (pemakaianMeter > 10.0) ? std::min(pemakaianMeter - 10.0, 10.0) : 0.0;
                    double blok3 = (pemakaianMeter > 20.0) ? (pemakaianMeter - 20.0) : 0.0;
                    double totalTagihan = (blok1 * tarif1) + (blok2 * tarif2) + (blok3 * tarif3) + admin;
                    // Penentuan kategori
                    // penentuan kategori pemakaian
                    if (dataUserPelanggan[selectedCardIndex].TARGETBULANAN > 0.0 && pemakaianMeter > dataUserPelanggan[selectedCardIndex].TARGETBULANAN){
                        dataPencatatan[jumlahTotalPencatatanData].KATEGORIPEMAKAIAN = "Boros";
                    } else if (dataUserPelanggan[selectedCardIndex].TARGETBULANAN > 0.0 && pemakaianMeter < 0.8 * dataUserPelanggan[selectedCardIndex].TARGETBULANAN) {
                        // pakai 0.8 agar pemakian dibawah 80% dianggap hemat
                        dataPencatatan[jumlahTotalPencatatanData].KATEGORIPEMAKAIAN = "Hemat";
                    } else {
                        dataPencatatan[jumlahTotalPencatatanData].KATEGORIPEMAKAIAN = "Normal";
                    }
                    // pEMBACAAN PERIODE
                    int periodeSekarang = 1;
                    if (selectedIndexHistory >= 0) {
                        periodeSekarang = (dataPencatatan[selectedIndexHistory].PERIODE % 12) + 1;
                    }
                    // Menyimpan data variable ke struct
                    int idxBaru = jumlahTotalPencatatanData;
                    dataPencatatan[idxBaru].ID = idxBaru + 1;
                    dataPencatatan[idxBaru].PELANGGANID = dataUserPelanggan[selectedCardIndex].ID;
                    dataPencatatan[idxBaru].PERIODE = periodeSekarang;
                    dataPencatatan[idxBaru].METERAWAL = meterAwal;
                    dataPencatatan[idxBaru].METERAKHIR = meterAkhir;
                    dataPencatatan[idxBaru].USAGEAIR = pemakaianMeter;
                    dataPencatatan[idxBaru].BILL = totalTagihan;
                    dataPencatatan[idxBaru].KATEGORIPEMAKAIAN = dataPencatatan[jumlahTotalPencatatanData].KATEGORIPEMAKAIAN;
                    jumlahTotalPencatatanData++;
                    dataUserPelanggan[selectedCardIndex].METERTERAKHIR = meterAkhir;
                    // update status
                    if (!registeredData && jumlahTotalDataOngoing > 0) {
                        jumlahTotalDataOngoing--;
                    }
                    // Update tampilan
                    std::string idPelangganDialog = dataUserPelanggan[selectedCardIndex].ID;
                    statusSaveData = false;
                    selectedCardIndex = -1;
                    catatMeter();
                    refreshSidebarSummary();
                    // Dialog suskses
                    auto dialogSukses = std::make_shared<cpptui::Dialog>(&menu, cpptui::BorderStyle::Rounded);
                    dialogSukses->set_color(cpptui::Color(72, 187, 120));
                    dialogSukses->set_title(" Success ");
                    dialogSukses->width = 54;
                    dialogSukses->height = 7;
                    dialogSukses->modal = true;
                    auto contentDialog = std::make_shared<cpptui::Vertical>();
                    auto labelSukses = std::make_shared<cpptui::Label>("[i] Berhasil Menyimpan Data [" + idPelangganDialog + "]");
                    labelSukses->fg_color = cpptui::Color(86, 204, 138);
                    labelSukses->fixed_height = 3;
                    auto centeredButtonTutupSukses = std::make_shared<cpptui::Align>(cpptui::Align::H::Center, cpptui::Align::V::Center);
                    centeredButtonTutupSukses->fixed_height = 1;
                    auto buttonTutupSukses = std::make_shared<cpptui::Button>("OK", [dialogSukses](){
                        dialogSukses->close();
                    });
                    buttonTutupSukses->fixed_width = 10;
                    buttonTutupSukses->fixed_height = 1;
                    buttonTutupSukses->bg_color = cpptui::Color(42, 54, 74);
                    buttonTutupSukses->hover_color = cpptui::Color(62, 78, 104);
                    buttonTutupSukses->focus_color = cpptui::Color(125, 185, 242);
                    // Layout Config Dialog Suskes
                    centeredButtonTutupSukses->add(buttonTutupSukses);
                    contentDialog->add(labelSukses);
                    contentDialog->add(centeredButtonTutupSukses);
                    dialogSukses->add(contentDialog);
                    dialogSukses->open();
                });
            // Layout COnfig tombol
            barisTombolBoxBorderSelectedCardData->add(buttonCancelSelectedCardDataPelanggan);
            barisTombolBoxBorderSelectedCardData->add(spacerButtonSelectedCardDataPelanggan);
            barisTombolBoxBorderSelectedCardData->add(buttonSimpanSelectedCardDataPelanggan);
            // Layout Config selected card
            contentBoxBorderSelectedCardDataPelanggan->add(labelPelangganSelectedCardDataPelanggan);
            contentBoxBorderSelectedCardDataPelanggan->add(labelLokasiSelectedCardDataPelanggan);
            contentBoxBorderSelectedCardDataPelanggan->add(labelGolonganSelectedCardDataPelanggan);
            contentBoxBorderSelectedCardDataPelanggan->add(labelMeterAwalSelectedCardDataPelanggan);
            contentBoxBorderSelectedCardDataPelanggan->add(labelTargetSelectedCardDataPelanggan);
                // Bagian bulan
                barisInputBulanSelectedCardDataPelanggan->add(labelInputBulanSelectedCardDataPelanggan);
                barisInputBulanSelectedCardDataPelanggan->add(labelPeriodeBulanSelectedCardDataPelanggan);
                barisInputBulanSelectedCardDataPelanggan->add(labelNamaBulanSelectedCardDataPelanggan);
                contentBoxBorderSelectedCardDataPelanggan->add(barisInputBulanSelectedCardDataPelanggan);
                // Bagian catat meter akhir
                barisInputCatatMeterTerakhirSelectedCardDataPelanggan->add(labelInputCatatMeterTerakhirSelectedCardDataPelanggan);
                barisInputCatatMeterTerakhirSelectedCardDataPelanggan->add(inputCatatMeterTerakhirSelectedCardDataPelanggan);
                contentBoxBorderSelectedCardDataPelanggan->add(barisInputCatatMeterTerakhirSelectedCardDataPelanggan);
            // LAYOUT APPLY
            boxBorderSelectedCardDataPelanggan->add(contentBoxBorderSelectedCardDataPelanggan);
            contentBoxBorderKiriCatatMeterAtas->add(boxBorderSelectedCardDataPelanggan);
            // maskuin tombol ke kontent
            contentBoxBorderKiriCatatMeterAtas->add(barisTombolBoxBorderSelectedCardData);
            auto contentBoxBorderCatatMeterAtas = std::make_shared<cpptui::Vertical>();
            boxBorderKananCatatMeterAtas->fixed_width = 50;
            boxBorderKananCatatMeterAtas->set_color(cpptui::Color(226, 232, 240));
            // Bagian Preview
            auto contentBoxBorderKananCatatMeterAtas = std::make_shared<cpptui::Vertical>();
            auto labelPreviewTagihan = std::make_shared<cpptui::Static>("");
            labelPreviewTagihan->fixed_height = 15;
            // System Logika Preview
            inputCatatMeterTerakhirSelectedCardDataPelanggan->on_change = [=](int Value){
                double meterAkhir = static_cast<double>(Value);
                double pemakaianMeter = std::max(0.0, meterAkhir - dataUserPelanggan[selectedCardIndex].METERTERAKHIR);
                double tarif1,tarif2,tarif3,admin;
                // System Tarif
                switch (dataUserPelanggan[selectedCardIndex].GOLONGAN) {
                    case 1:
                        tarif1 = 2000.0,
                        tarif2 = 3000.0,
                        tarif3 = 5000.0,
                        admin = 10000.0;
                        break;
                    case 2:
                        tarif1 = 3000.0,
                        tarif2 = 4500.0,
                        tarif3 = 6500.0,
                        admin = 15000.0;
                        break;
                    case 3:
                        tarif1 = 4500.0,
                        tarif2 = 6000.0,
                        tarif3 = 8500.0,
                        admin = 25000.0;
                        break;
                }
                // Blok pemakaian
                double blok1 = std::min(pemakaianMeter, 10.0);
                double blok2 = (pemakaianMeter > 10.0) ? std::min(pemakaianMeter - 10.0, 10.0) : 0.0;
                double blok3 = (pemakaianMeter > 20.0) ? (pemakaianMeter - 20.0) : 0.0;
                double totalTagihan = (blok1 * tarif1) + (blok2 * tarif2) + (blok3 * tarif3) + admin;
                // penentuan kategori pemakaian
                auto warnaStatus = cpptui::Color::White();
                if (jumlahTotalPencatatanData < maxDataPencatatan) {
                    if (dataUserPelanggan[selectedCardIndex].TARGETBULANAN > 0.0 && pemakaianMeter > dataUserPelanggan[selectedCardIndex].TARGETBULANAN) {
                        dataPencatatan[jumlahTotalPencatatanData].KATEGORIPEMAKAIAN = "Boros";
                        warnaStatus = cpptui::Color(242, 118, 124);
                    } else if (dataUserPelanggan[selectedCardIndex].TARGETBULANAN > 0.0 && pemakaianMeter < 0.8 * dataUserPelanggan[selectedCardIndex].TARGETBULANAN) {
                        dataPencatatan[jumlahTotalPencatatanData].KATEGORIPEMAKAIAN = "Hemat";
                        warnaStatus = cpptui::Color(86, 204, 138);
                    } else {
                        dataPencatatan[jumlahTotalPencatatanData].KATEGORIPEMAKAIAN = "Normal";
                        warnaStatus = cpptui::Color(240, 192, 85);
                    }
                }
                // Isian Data Preview
                cpptui::StyledText isiLabelPreview;
                isiLabelPreview.add("Meter Awal          : " + std::format("{:.2f}", dataUserPelanggan[selectedCardIndex].METERTERAKHIR) + "m³\n")
                               .add("Meter Terakhir      : " + std::format("{:.2f}", meterAkhir) + "m³\n")
                               .add("Pemakaian           : ").bold(std::format("{:.2f}", pemakaianMeter) + "m³\n")
                               .add("----------------------------------------------------------------------------\n")
                               .add("Tarif 1(0-10)       : " + formatRupiah(blok1 * tarif1) + "\n")
                               .add("Tarif 2(10-20)      : " + formatRupiah(blok2 * tarif2) + "\n")
                               .add("Tarif 3(>20)        : " + formatRupiah(blok3 * tarif3) + "\n")
                               .add("Admin               : " + formatRupiah(admin) + "\n")
                               .add("----------------------------------------------------------------------------\n")
                               .add("Total               : ").colored(formatRupiah(totalTagihan) + "\n", cpptui::Color(125, 185, 242))
                               .add("Kategori Pemakaian  : ").colored(dataPencatatan[jumlahTotalPencatatanData].KATEGORIPEMAKAIAN, warnaStatus);
                labelPreviewTagihan->set_text(isiLabelPreview);
            };
            // Layout COnfig boxkanan
            contentBoxBorderKananCatatMeterAtas->add(labelPreviewTagihan);
            boxBorderKananCatatMeterAtas->add(contentBoxBorderKananCatatMeterAtas);
        }
    // bagian bawah
    // List Pelanggan
    auto layoutBawahCatatMeter = std::make_shared<cpptui::Horizontal>();
    auto boxBorderCatatMeterBawah = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
    boxBorderCatatMeterBawah->set_title("List Data Pelanggan", cpptui::Alignment::Left);
    // boxBorderCatatMeterBawah->set_color(cpptui::Color(104, 144, 192));
    auto contentScrollPelangganBoxBorderCatatMeterBawah = std::make_shared<cpptui::ScrollableVertical>();
    auto gridPelangganCatatMeterBawah = std::make_shared<cpptui::Grid>();
    const int kolomGridPelanggan = 3;
    const int tinggiCardPelanggan = 6;
    if (jumlahTotalData <= 0) {
        auto labelDataKosongCatatMeterBawah = std::make_shared<cpptui::Label>("Belum ada data pelanggan terdaftar");
        labelDataKosongCatatMeterBawah->fixed_height = 1;
        contentScrollPelangganBoxBorderCatatMeterBawah->add(labelDataKosongCatatMeterBawah);
    }
    // Pengambilan dan pemisahan data pending dan data sudah ada
    for (int i = 0; i < jumlahTotalData; i++) {
        bool registeredData = false;
        for (int j = 0; j < jumlahTotalPencatatanData; j++) {
            if (dataPencatatan[j].PELANGGANID == dataUserPelanggan[i].ID) {
                registeredData = true;
                break;
            }
        }
        // Genearte pelanngan dataccard;
        auto cardDataPelanggan = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
        cardDataPelanggan->set_title(dataUserPelanggan[i].ID + (registeredData ? " REGISTERED " : " PENDING "),cpptui::Alignment::Left);
        // WARNA BUATSTATUS PELANGGAN
        if (i == selectedCardIndex) {
            cardDataPelanggan->set_color(cpptui::Color::Cyan());
        } else if (registeredData) {
            cardDataPelanggan->set_color(cpptui::Color(86, 204, 138));
        }
        // Isian card data pelanggan
        auto contentCardDataPelanggan = std::make_shared<cpptui::Vertical>();
        auto labelNamaCardDataPelanggan = std::make_shared<cpptui::Label>(dataUserPelanggan[i].NAMA);
        labelNamaCardDataPelanggan->fixed_height=1;
        labelNamaCardDataPelanggan->fg_color = cpptui::Color(125, 185, 242);
        auto buttonPilihCardDataPelanggan = std::make_shared<cpptui::Button>(
          (i == selectedCardIndex) ? "Sedang Dicatat" : "Catat ->",
          [i](){
            selectedCardIndex = i;
            catatMeter();
          }
        );
        auto labelInfo1CardDataPelanggan = std::make_shared<cpptui::Label>(
            "Golongan " + std::to_string(dataUserPelanggan[i].GOLONGAN) + " | " + "Meter: " + std::format("{:.2f}", dataUserPelanggan[i].METERTERAKHIR) + " m³"
        );
        auto labelInfo2CardDataPelanggan = std::make_shared<cpptui::Label>("Target: " + std::format("{:.2f}", dataUserPelanggan[i].TARGETBULANAN) + " m³");
        contentCardDataPelanggan->add(labelNamaCardDataPelanggan);
        contentCardDataPelanggan->add(labelInfo1CardDataPelanggan);
        contentCardDataPelanggan->add(labelInfo2CardDataPelanggan);
        contentCardDataPelanggan->add(buttonPilihCardDataPelanggan);
        cardDataPelanggan->add(contentCardDataPelanggan);
        int row = i / kolomGridPelanggan;
        int col = i % kolomGridPelanggan;
        gridPelangganCatatMeterBawah->add_item(cardDataPelanggan, row, col);
    }
    int totalBarisGrid = (jumlahTotalData + kolomGridPelanggan - 1) / kolomGridPelanggan;
    gridPelangganCatatMeterBawah->row_heights.assign(totalBarisGrid, tinggiCardPelanggan);
    gridPelangganCatatMeterBawah->fixed_height = totalBarisGrid * tinggiCardPelanggan;
    contentScrollPelangganBoxBorderCatatMeterBawah->add(gridPelangganCatatMeterBawah);
    // Layout Config Catat Meter
    // Atas
    boxBorderKiriCatatMeterAtas->add(contentBoxBorderKiriCatatMeterAtas);
    layoutAtasCatatMeter->add(boxBorderKiriCatatMeterAtas);
    layoutAtasCatatMeter->add(boxBorderKananCatatMeterAtas);
    contentKanan->add(layoutAtasCatatMeter);
    // Bawah
    boxBorderCatatMeterBawah->add(contentScrollPelangganBoxBorderCatatMeterBawah);
    layoutBawahCatatMeter->add(boxBorderCatatMeterBawah);
    contentKanan->add(layoutBawahCatatMeter);
}

void tagihan() {
    borderKanan->set_title("Tagihan");
    activePage = "Tagihan";
    contentKanan->clear_children();

    static int selectedHistoryIndex = -1;
    if (selectedHistoryIndex >= jumlahTotalPencatatanData) {
        selectedHistoryIndex = -1;
    }

    const std::string namaBulan[13] = {
        "", "Jan", "Feb", "Mar", "Apr", "Mei", "Jun",
        "Jul", "Agu", "Sep", "Okt", "Nov", "Des"
    };

    // Hitung ringkasan keseluruhan dari dataPencatatan
    double totalSemuaAir = 0.0;
    double totalSemuaTagihan = 0.0;
    int countHemat = 0, countNormal = 0, countBoros = 0;

    for (int i = 0; i < jumlahTotalPencatatanData; i++) {
        totalSemuaAir += dataPencatatan[i].USAGEAIR;
        totalSemuaTagihan += dataPencatatan[i].BILL;
        if (dataPencatatan[i].KATEGORIPEMAKAIAN == "Hemat") {
            countHemat++;
        } else if (dataPencatatan[i].KATEGORIPEMAKAIAN == "Boros") {
            countBoros++;
        } else {
            countNormal++;
        }
    }

    // ==================== BAGIAN ATAS ====================
    auto layoutAtasTagihan = std::make_shared<cpptui::Horizontal>();
    layoutAtasTagihan->fixed_height = 16;

    // Box Kiri: Ringkasan Tagihan
    auto boxRingkasan = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
    boxRingkasan->set_title(" Ringkasan Tagihan ", cpptui::Alignment::Left);

    auto contentRingkasan = std::make_shared<cpptui::Vertical>();
    cpptui::StyledText teksRingkasan;
    teksRingkasan
        .add("Total Transaksi     : ").bold(std::to_string(jumlahTotalPencatatanData) + " catatan\n")
        .add("Total Pemakaian Air : ").bold(std::format("{:.2f}", totalSemuaAir) + " m³\n")
        .add("Total Tagihan Masuk : ").colored_bold(formatRupiah(totalSemuaTagihan) + "\n", cpptui::Color(125, 185, 242))
        .add("------------------------------------------\n")
        .add("Kategori Hemat      : ").colored_bold(std::to_string(countHemat) + " catatan\n", cpptui::Color(86, 204, 138))
        .add("Kategori Normal     : ").colored_bold(std::to_string(countNormal) + " catatan\n", cpptui::Color(240, 192, 85))
        .add("Kategori Boros      : ").colored_bold(std::to_string(countBoros) + " catatan\n", cpptui::Color(242, 118, 124));

    auto labelRingkasan = std::make_shared<cpptui::Static>(teksRingkasan);
    labelRingkasan->fixed_height = 8;

    auto infoPilih = std::make_shared<cpptui::Paragraph>(
        "Pilih salah satu kartu riwayat di bawah untuk melihat rincian struk pembayaran lengkap."
    );
    infoPilih->word_wrap = true;
    infoPilih->fixed_width = 45;
    infoPilih->fixed_height = 3;
    infoPilih->fg_color = cpptui::Color(148, 163, 184);

    contentRingkasan->add(labelRingkasan);
    contentRingkasan->add(infoPilih);
    boxRingkasan->add(contentRingkasan);

    // Box Kanan: Detail Struk Tagihan
    auto boxDetailStruk = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
    boxDetailStruk->set_title(" Detail Struk Tagihan ", cpptui::Alignment::Left);

    auto contentDetailStruk = std::make_shared<cpptui::Vertical>();

    if (selectedHistoryIndex < 0) {
        auto centeredKosong = std::make_shared<cpptui::Align>(cpptui::Align::H::Center, cpptui::Align::V::Center);
        auto labelKosong = std::make_shared<cpptui::Label>("Belum ada struk tagihan yang dipilih.");
        labelKosong->fg_color = cpptui::Color(148, 163, 184);
        labelKosong->fixed_height = 1;
        centeredKosong->add(labelKosong);
        contentDetailStruk->add(centeredKosong);
    } else {
        const history& h = dataPencatatan[selectedHistoryIndex];

        // Cari data pelanggan terkait secara manual
        std::string namaPelanggan = "Tidak Ditemukan";
        std::string lokasiPelanggan = "-";
        int golPelanggan = 1;
        for (int k = 0; k < jumlahTotalData; k++) {
            if (dataUserPelanggan[k].ID == h.PELANGGANID) {
                namaPelanggan = dataUserPelanggan[k].NAMA;
                lokasiPelanggan = dataUserPelanggan[k].LOKASI;
                golPelanggan = dataUserPelanggan[k].GOLONGAN;
                break;
            }
        }

        // Hitung rincian blok tarif untuk tampilan struk
        double tarif1 = 2000.0, tarif2 = 3000.0, tarif3 = 5000.0, admin = 10000.0;
        std::string namaGol = "Rumah Tangga";
        if (golPelanggan == 2) {
            tarif1 = 3000.0; tarif2 = 4500.0; tarif3 = 6500.0; admin = 15000.0;
            namaGol = "Usaha/Niaga";
        } else if (golPelanggan == 3) {
            tarif1 = 4500.0; tarif2 = 6000.0; tarif3 = 8500.0; admin = 25000.0;
            namaGol = "Industri";
        }

        double blok1 = std::min(h.USAGEAIR, 10.0);
        double blok2 = (h.USAGEAIR > 10.0) ? std::min(h.USAGEAIR - 10.0, 10.0) : 0.0;
        double blok3 = (h.USAGEAIR > 20.0) ? (h.USAGEAIR - 20.0) : 0.0;

        auto warnaKategori = cpptui::Color(240, 192, 85);
        if (h.KATEGORIPEMAKAIAN == "Hemat") {
            warnaKategori = cpptui::Color(86, 204, 138);
        } else if (h.KATEGORIPEMAKAIAN == "Boros") {
            warnaKategori = cpptui::Color(242, 118, 124);
        }

        std::string teksBulan = (h.PERIODE >= 1 && h.PERIODE <= 12)
            ? std::to_string(h.PERIODE) + " (" + namaBulan[h.PERIODE] + ")"
            : std::to_string(h.PERIODE);

        cpptui::StyledText struk;
        struk.add("No. Transaksi : ").bold("#" + std::to_string(h.ID) + " | Bulan ke-" + teksBulan + "\n")
             .add("Pelanggan     : " + h.PELANGGANID + " - " + namaPelanggan + "\n")
             .add("Gol / Lokasi  : Gol. " + std::to_string(golPelanggan) + " (" + namaGol + ") | " + lokasiPelanggan + "\n")
             .add("Meteran       : " + std::format("{:.2f}", h.METERAWAL) + " -> " + std::format("{:.2f}", h.METERAKHIR) + " m³ ")
             .bold("(" + std::format("{:.2f}", h.USAGEAIR) + " m³)\n")
             .add("--------------------------------------------------\n")
             .add("Blok 1 (0-10) : " + formatRupiah(blok1 * tarif1) + "\n")
             .add("Blok 2 (10-20): " + formatRupiah(blok2 * tarif2) + "\n")
             .add("Blok 3 (>20)  : " + formatRupiah(blok3 * tarif3) + "\n")
             .add("Biaya Admin   : " + formatRupiah(admin) + "\n")
             .add("--------------------------------------------------\n")
             .add("TOTAL TAGIHAN : ").colored_bold(formatRupiah(h.BILL) + "\n", cpptui::Color(125, 185, 242))
             .add("Status Pakai  : ").colored_bold(h.KATEGORIPEMAKAIAN, warnaKategori);

        auto labelStruk = std::make_shared<cpptui::Static>(struk);
        labelStruk->fixed_height = 12;

        auto btnTutupStruk = std::make_shared<cpptui::Button>("Tutup Detail", []() {
            selectedHistoryIndex = -1;
            tagihan();
        });
        btnTutupStruk->fixed_height = 1;
        btnTutupStruk->fixed_width = 18;

        contentDetailStruk->add(labelStruk);
        contentDetailStruk->add(btnTutupStruk);
    }

    boxDetailStruk->add(contentDetailStruk);
    layoutAtasTagihan->add(boxRingkasan);
    layoutAtasTagihan->add(boxDetailStruk);

    // ==================== BAGIAN BAWAH ====================
    auto boxListTagihan = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
    boxListTagihan->set_title(" Riwayat Tagihan Pelanggan ", cpptui::Alignment::Left);

    auto scrollListTagihan = std::make_shared<cpptui::ScrollableVertical>();
    auto gridTagihan = std::make_shared<cpptui::Grid>();
    const int kolomGrid = 3;
    const int tinggiCard = 7;

    if (jumlahTotalPencatatanData <= 0) {
        auto labelKosong = std::make_shared<cpptui::Label>("Belum ada data tagihan tercatat. Silakan catat meter terlebih dahulu.");
        labelKosong->fg_color = cpptui::Color(148, 163, 184);
        labelKosong->fixed_height = 1;
        scrollListTagihan->add(labelKosong);
    } else {
        int pos = 0;
        // Urutkan tampilan dari transaksi terbaru ke terlama
        for (int i = jumlahTotalPencatatanData - 1; i >= 0; i--) {
            const history& h = dataPencatatan[i];

            std::string namaPelanggan = h.PELANGGANID;
            for (int k = 0; k < jumlahTotalData; k++) {
                if (dataUserPelanggan[k].ID == h.PELANGGANID) {
                    namaPelanggan = dataUserPelanggan[k].NAMA;
                    break;
                }
            }

            auto card = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
            std::string teksBulan = (h.PERIODE >= 1 && h.PERIODE <= 12) ? namaBulan[h.PERIODE] : std::to_string(h.PERIODE);
            card->set_title(" #" + std::to_string(h.ID) + " " + h.PELANGGANID + " (" + teksBulan + ") ", cpptui::Alignment::Left);

            if (i == selectedHistoryIndex) {
                card->set_color(cpptui::Color::Cyan());
            } else if (h.KATEGORIPEMAKAIAN == "Boros") {
                card->set_color(cpptui::Color(242, 118, 124));
            } else if (h.KATEGORIPEMAKAIAN == "Hemat") {
                card->set_color(cpptui::Color(86, 204, 138));
            } else {
                card->set_color(cpptui::Color(240, 192, 85));
            }

            auto contentCard = std::make_shared<cpptui::Vertical>();

            auto lblNama = std::make_shared<cpptui::Label>(namaPelanggan);
            lblNama->fixed_height = 1;
            lblNama->fg_color = cpptui::Color(125, 185, 242);

            auto lblPakai = std::make_shared<cpptui::Label>(
                "Pakai : " + std::format("{:.2f}", h.USAGEAIR) + " m³ | " + h.KATEGORIPEMAKAIAN
            );
            lblPakai->fixed_height = 1;

            auto lblBill = std::make_shared<cpptui::Label>("Tagihan: " + formatRupiah(h.BILL));
            lblBill->fixed_height = 1;
            lblBill->fg_color = cpptui::Color(226, 232, 240);

            auto btnStruk = std::make_shared<cpptui::Button>(
                (i == selectedHistoryIndex) ? "Sedang Dibuka" : "Lihat Struk ->",
                [i]() {
                    selectedHistoryIndex = i;
                    tagihan();
                }
            );
            btnStruk->fixed_height = 1;

            contentCard->add(lblNama);
            contentCard->add(lblPakai);
            contentCard->add(lblBill);
            contentCard->add(btnStruk);
            card->add(contentCard);

            int row = pos / kolomGrid;
            int col = pos % kolomGrid;
            gridTagihan->add_item(card, row, col);
            pos++;
        }

        int totalBaris = (jumlahTotalPencatatanData + kolomGrid - 1) / kolomGrid;
        gridTagihan->row_heights.assign(totalBaris, tinggiCard);
        gridTagihan->fixed_height = totalBaris * tinggiCard;
        scrollListTagihan->add(gridTagihan);
    }

    boxListTagihan->add(scrollListTagihan);

    // Apply ke contentKanan
    contentKanan->add(layoutAtasTagihan);
    contentKanan->add(boxListTagihan);
}

void cariFilter() {
    borderKanan->set_title("Cari atau Filter Data Pelanggan");
    activePage = "cariFilter";
    contentKanan->clear_children();

    // Helper manual ubah string ke huruf kecil (case-insensitive tanpa library tambahan)
    auto toLowerManual = [](const std::string& teks) {
        std::string hasil = teks;
        for (size_t i = 0; i < hasil.size(); i++) {
            if (hasil[i] >= 'A' && hasil[i] <= 'Z') {
                hasil[i] = static_cast<char>(hasil[i] + ('a' - 'A'));
            }
        }
        return hasil;
    };

    // ==================== 1. PANEL FILTER ATAS ====================
    auto boxFilter = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
    boxFilter->set_title(" Pencarian & Filter Data ", cpptui::Alignment::Left);
    boxFilter->set_color(cpptui::Color(75, 92, 116));
    boxFilter->fixed_height = 8;

    auto contentFilter = std::make_shared<cpptui::Vertical>();

    // Baris 1: Input Keyword + Tombol Cari & Reset
    auto barisCari = std::make_shared<cpptui::Horizontal>();
    barisCari->fixed_height = 1;

    auto labelCari = std::make_shared<cpptui::Label>("Cari ID / Nama      : ");
    labelCari->fixed_width = 22;
    labelCari->fg_color = cpptui::Color(226, 232, 240);

    auto inputCari = std::make_shared<cpptui::Input>();
    inputCari->fixed_width = 40;
    inputCari->placeholder = "Ketik ID (STN001), Nama, atau Lokasi...";
    inputCari->bg_color = cpptui::Color(24, 33, 49);
    inputCari->fg_color = cpptui::Color(241, 245, 249);
    inputCari->focused_bg_color = cpptui::Color(37, 52, 77);
    inputCari->focused_fg_color = cpptui::Color(255, 255, 255);
    inputCari->placeholder_color = cpptui::Color(100, 116, 139);
    inputCari->cursor_color = cpptui::Color(125, 185, 242);

    auto spCari1 = std::make_shared<cpptui::Label>("");
    spCari1->fixed_width = 2;

    auto buttonCari = std::make_shared<cpptui::Button>("Cari");
    buttonCari->fixed_width = 10;
    buttonCari->fixed_height = 1;
    buttonCari->bg_color = cpptui::Color(38, 78, 134);
    buttonCari->hover_color = cpptui::Color(52, 102, 170);
    buttonCari->focus_color = cpptui::Color(125, 185, 242);

    auto spCari2 = std::make_shared<cpptui::Label>("");
    spCari2->fixed_width = 2;

    auto buttonReset = std::make_shared<cpptui::Button>("Reset", []() {
        cariFilter();
    });
    buttonReset->fixed_width = 10;
    buttonReset->fixed_height = 1;
    buttonReset->bg_color = cpptui::Color(42, 54, 74);
    buttonReset->hover_color = cpptui::Color(62, 78, 104);
    buttonReset->focus_color = cpptui::Color(125, 185, 242);

    barisCari->add(labelCari);
    barisCari->add(inputCari);
    barisCari->add(spCari1);
    barisCari->add(buttonCari);
    barisCari->add(spCari2);
    barisCari->add(buttonReset);

    // Baris 2: Filter Golongan
    auto barisGolongan = std::make_shared<cpptui::Horizontal>();
    barisGolongan->fixed_height = 1;

    auto labelGolongan = std::make_shared<cpptui::Label>("Filter Golongan     : ");
    labelGolongan->fixed_width = 22;
    labelGolongan->fg_color = cpptui::Color(226, 232, 240);

    auto radioFilterGolongan = std::make_shared<cpptui::RadioSet>();
    radioFilterGolongan->set_options({
        "Semua",
        "Gol. 1 (RT)",
        "Gol. 2 (Usaha)",
        "Gol. 3 (Industri)"
    });
    radioFilterGolongan->horizontal = true;
    radioFilterGolongan->selected_index = 0;
    radioFilterGolongan->fixed_width = 70;
    radioFilterGolongan->bg_color = cpptui::Color(18, 24, 38);
    radioFilterGolongan->fg_color = cpptui::Color(203, 213, 225);

    barisGolongan->add(labelGolongan);
    barisGolongan->add(radioFilterGolongan);

    // Baris 3: Filter Status / Kategori Pemakaian
    auto barisStatus = std::make_shared<cpptui::Horizontal>();
    barisStatus->fixed_height = 1;

    auto labelStatus = std::make_shared<cpptui::Label>("Filter Status       : ");
    labelStatus->fixed_width = 22;
    labelStatus->fg_color = cpptui::Color(226, 232, 240);

    auto radioFilterStatus = std::make_shared<cpptui::RadioSet>();
    radioFilterStatus->set_options({
        "Semua",
        "Pending",
        "Hemat",
        "Normal",
        "Boros"
    });
    radioFilterStatus->horizontal = true;
    radioFilterStatus->selected_index = 0;
    radioFilterStatus->fixed_width = 70;
    radioFilterStatus->bg_color = cpptui::Color(18, 24, 38);
    radioFilterStatus->fg_color = cpptui::Color(203, 213, 225);

    barisStatus->add(labelStatus);
    barisStatus->add(radioFilterStatus);

    // Baris 4: Info Jumlah Hasil
    auto labelInfoHasil = std::make_shared<cpptui::Label>("");
    labelInfoHasil->fixed_height = 1;
    labelInfoHasil->fg_color = cpptui::Color(147, 197, 253);

    contentFilter->add(barisCari);
    contentFilter->add(barisGolongan);
    contentFilter->add(barisStatus);
    contentFilter->add(labelInfoHasil);
    boxFilter->add(contentFilter);

    // ==================== 2. AREA HASIL PENCARIAN ====================
    auto boxHasil = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
    boxHasil->set_title(" Hasil Pencarian Pelanggan ", cpptui::Alignment::Left);
    boxHasil->set_color(cpptui::Color(75, 92, 116));

    auto scrollHasil = std::make_shared<cpptui::ScrollableVertical>();
    scrollHasil->scrollbar_track_color = cpptui::Color(24, 33, 49);
    scrollHasil->scrollbar_thumb_color = cpptui::Color(75, 92, 116);

    auto contentHasil = std::make_shared<cpptui::Vertical>();
    scrollHasil->add(contentHasil);
    boxHasil->add(scrollHasil);

    // ==================== 3. LOGIKA PENCARIAN & FILTER MANUAL ====================
    auto renderHasil = [=]() {
        contentHasil->clear_children();

        std::string keywordLower = toLowerManual(inputCari->get_value());
        int filterGol = radioFilterGolongan->selected_index;  // 0=Semua, 1..3=Golongan
        int filterStat = radioFilterStatus->selected_index;   // 0=Semua, 1=Pending, 2=Hemat, 3=Normal, 4=Boros

        int matchedIdx[dataMax];
        std::string matchedStatus[dataMax];
        double matchedTotalAir[dataMax];
        double matchedTotalBill[dataMax];
        int matchedCatatCount[dataMax];
        int matchedCount = 0;

        for (int i = 0; i < jumlahTotalData; i++) {
            const pelanggan& p = dataUserPelanggan[i];

            // Cek kecocokan keyword pada ID, Nama, atau Lokasi
            if (!keywordLower.empty()) {
                std::string idLow = toLowerManual(p.ID);
                std::string namaLow = toLowerManual(p.NAMA);
                std::string lokasiLow = toLowerManual(p.LOKASI);
                if (idLow.find(keywordLower) == std::string::npos &&
                    namaLow.find(keywordLower) == std::string::npos &&
                    lokasiLow.find(keywordLower) == std::string::npos) {
                    continue;
                }
            }

            // Cek filter golongan
            if (filterGol != 0 && p.GOLONGAN != filterGol) {
                continue;
            }

            // Cari status terakhir & akumulasi riwayat pelanggan ini secara manual
            int idxHistTerakhir = -1;
            double totalAir = 0.0;
            double totalBill = 0.0;
            int jmlCatat = 0;
            for (int j = 0; j < jumlahTotalPencatatanData; j++) {
                if (dataPencatatan[j].PELANGGANID == p.ID) {
                    idxHistTerakhir = j;
                    totalAir += dataPencatatan[j].USAGEAIR;
                    totalBill += dataPencatatan[j].BILL;
                    jmlCatat++;
                }
            }

            std::string statusPelanggan = (idxHistTerakhir >= 0)
                ? dataPencatatan[idxHistTerakhir].KATEGORIPEMAKAIAN
                : "Pending";

            // Cek filter status
            if (filterStat == 1 && statusPelanggan != "Pending") continue;
            if (filterStat == 2 && statusPelanggan != "Hemat") continue;
            if (filterStat == 3 && statusPelanggan != "Normal") continue;
            if (filterStat == 4 && statusPelanggan != "Boros") continue;

            matchedIdx[matchedCount] = i;
            matchedStatus[matchedCount] = statusPelanggan;
            matchedTotalAir[matchedCount] = totalAir;
            matchedTotalBill[matchedCount] = totalBill;
            matchedCatatCount[matchedCount] = jmlCatat;
            matchedCount++;
        }

        labelInfoHasil->set_text(
            "[i] Menampilkan " + std::to_string(matchedCount) +
            " dari " + std::to_string(jumlahTotalData) + " pelanggan terdaftar"
        );

        if (jumlahTotalData <= 0) {
            auto lblKosong = std::make_shared<cpptui::Label>("Belum ada data pelanggan terdaftar.");
            lblKosong->fg_color = cpptui::Color(148, 163, 184);
            lblKosong->fixed_height = 1;
            contentHasil->fixed_height = 2;
            contentHasil->add(lblKosong);
            return;
        }

        if (matchedCount == 0) {
            auto lblTidakCocok = std::make_shared<cpptui::Label>(
                "Tidak ditemukan pelanggan yang sesuai dengan kata kunci atau filter."
            );
            lblTidakCocok->fg_color = cpptui::Color(240, 192, 85);
            lblTidakCocok->fixed_height = 1;
            contentHasil->fixed_height = 2;
            contentHasil->add(lblTidakCocok);
            return;
        }

        auto gridHasil = std::make_shared<cpptui::Grid>();
        const int kolomGrid = 3;
        const int tinggiCard = 6;

        for (int m = 0; m < matchedCount; m++) {
            const pelanggan& p = dataUserPelanggan[matchedIdx[m]];
            const std::string& st = matchedStatus[m];

            auto card = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
            card->set_title(" " + p.ID + " [" + st + "] ", cpptui::Alignment::Left);

            if (st == "Hemat") {
                card->set_color(cpptui::Color(86, 204, 138));
            } else if (st == "Normal") {
                card->set_color(cpptui::Color(240, 192, 85));
            } else if (st == "Boros") {
                card->set_color(cpptui::Color(242, 118, 124));
            } else {
                card->set_color(cpptui::Color(100, 120, 148));
            }

            auto contentCard = std::make_shared<cpptui::Vertical>();

            std::string namaGol = (p.GOLONGAN == 1) ? "Rumah Tangga"
                                : (p.GOLONGAN == 2 ? "Usaha/Niaga" : "Industri");

            auto lblNama = std::make_shared<cpptui::Label>(p.NAMA);
            lblNama->fixed_height = 1;
            lblNama->fg_color = cpptui::Color(125, 185, 242);

            auto lblGolLok = std::make_shared<cpptui::Label>(
                "Gol. " + std::to_string(p.GOLONGAN) + " (" + namaGol + ") | " + p.LOKASI
            );
            lblGolLok->fixed_height = 1;
            lblGolLok->fg_color = cpptui::Color(203, 213, 225);

            auto lblMeter = std::make_shared<cpptui::Label>(
                "Meter: " + std::format("{:.2f}", p.METERTERAKHIR) +
                " m³ | Target: " + std::format("{:.2f}", p.TARGETBULANAN) + " m³"
            );
            lblMeter->fixed_height = 1;

            auto lblRingkas = std::make_shared<cpptui::Label>(
                matchedCatatCount[m] > 0
                    ? "Total: " + std::format("{:.2f}", matchedTotalAir[m]) + " m³ | " +
                      formatRupiah(matchedTotalBill[m]) + " (" + std::to_string(matchedCatatCount[m]) + " bln)"
                    : "Belum ada pencatatan meter"
            );
            lblRingkas->fixed_height = 1;
            lblRingkas->fg_color = (matchedCatatCount[m] > 0)
                ? cpptui::Color(226, 232, 240)
                : cpptui::Color(148, 163, 184);

            contentCard->add(lblNama);
            contentCard->add(lblGolLok);
            contentCard->add(lblMeter);
            contentCard->add(lblRingkas);
            card->add(contentCard);

            int row = m / kolomGrid;
            int col = m % kolomGrid;
            gridHasil->add_item(card, row, col);
        }

        int totalBaris = (matchedCount + kolomGrid - 1) / kolomGrid;
        gridHasil->row_heights.assign(totalBaris, tinggiCard);
        gridHasil->fixed_height = totalBaris * tinggiCard;
        contentHasil->fixed_height = totalBaris * tinggiCard;
        contentHasil->add(gridHasil);
    };

    // Hubungkan trigger tombol & RadioSet
    buttonCari->set_on_click([=]() {
        renderHasil();
    });
    radioFilterGolongan->on_change = [=](int) {
        renderHasil();
    };
    radioFilterStatus->on_change = [=](int) {
        renderHasil();
    };

    // Tampilkan semua data saat halaman pertama kali dibuka
    renderHasil();

    // Apply ke contentKanan
    contentKanan->add(boxFilter);
    contentKanan->add(boxHasil);
}

void analisisPeringkat() {
    borderKanan->set_title("Analisis atau Peringkat Data Pelanggan");
    activePage = "analisisPeringkat";
    contentKanan->clear_children();

    // 0 = Pemakaian Tertinggi (Terboros), 1 = Tagihan Tertinggi, 2 = Pemakaian Terendah (Terhemat)
    static int modeSort = 0;

    struct DataPeringkat {
        int indexPelanggan;
        double totalPemakaian;
        double totalTagihan;
        double rataPemakaian;
        int jumlahCatatan;
        std::string statusTerakhir;
    };

    // ==================== 1. HITUNG STATISTIK GLOBAL & PER GOLONGAN ====================
    double totalSemuaAir = 0.0;
    double totalSemuaTagihan = 0.0;
    int countHemat = 0, countNormal = 0, countBoros = 0;

    // Indeks 1..3 sesuai nomor golongan (1=Rumah Tangga, 2=Usaha/Niaga, 3=Industri)
    double airGol[4] = {0.0, 0.0, 0.0, 0.0};
    double tagihanGol[4] = {0.0, 0.0, 0.0, 0.0};
    int catatanGol[4] = {0, 0, 0, 0};

    for (int i = 0; i < jumlahTotalPencatatanData; i++) {
        const history& h = dataPencatatan[i];
        totalSemuaAir += h.USAGEAIR;
        totalSemuaTagihan += h.BILL;

        if (h.KATEGORIPEMAKAIAN == "Hemat") {
            countHemat++;
        } else if (h.KATEGORIPEMAKAIAN == "Boros") {
            countBoros++;
        } else {
            countNormal++;
        }

        // Cari golongan pelanggan untuk catatan ini secara manual
        for (int k = 0; k < jumlahTotalData; k++) {
            if (dataUserPelanggan[k].ID == h.PELANGGANID) {
                int g = dataUserPelanggan[k].GOLONGAN;
                if (g >= 1 && g <= 3) {
                    airGol[g] += h.USAGEAIR;
                    tagihanGol[g] += h.BILL;
                    catatanGol[g]++;
                }
                break;
            }
        }
    }

    double rataGlobalAir = (jumlahTotalPencatatanData > 0)
        ? (totalSemuaAir / jumlahTotalPencatatanData)
        : 0.0;

    // ==================== 2. AGREGASI DATA PER PELANGGAN ====================
    DataPeringkat daftarPeringkat[dataMax];
    int jumlahPeringkat = 0;

    for (int i = 0; i < jumlahTotalData; i++) {
        double sumAir = 0.0;
        double sumBill = 0.0;
        int countCat = 0;
        std::string lastStatus = "Normal";

        for (int j = 0; j < jumlahTotalPencatatanData; j++) {
            if (dataPencatatan[j].PELANGGANID == dataUserPelanggan[i].ID) {
                sumAir += dataPencatatan[j].USAGEAIR;
                sumBill += dataPencatatan[j].BILL;
                countCat++;
                lastStatus = dataPencatatan[j].KATEGORIPEMAKAIAN;
            }
        }

        // Masukkan pelanggan yang sudah memiliki minimal 1 catatan meter
        if (countCat > 0) {
            daftarPeringkat[jumlahPeringkat].indexPelanggan = i;
            daftarPeringkat[jumlahPeringkat].totalPemakaian = sumAir;
            daftarPeringkat[jumlahPeringkat].totalTagihan = sumBill;
            daftarPeringkat[jumlahPeringkat].rataPemakaian = sumAir / countCat;
            daftarPeringkat[jumlahPeringkat].jumlahCatatan = countCat;
            daftarPeringkat[jumlahPeringkat].statusTerakhir = lastStatus;
            jumlahPeringkat++;
        }
    }

    // ==================== 3. SORTING MANUAL (SELECTION SORT) ====================
    for (int i = 0; i < jumlahPeringkat - 1; i++) {
        int targetIdx = i;
        for (int j = i + 1; j < jumlahPeringkat; j++) {
            bool lebihCocok = false;
            if (modeSort == 0) {
                // Terboros: total pemakaian terbesar dulu (DESC)
                lebihCocok = daftarPeringkat[j].totalPemakaian > daftarPeringkat[targetIdx].totalPemakaian;
            } else if (modeSort == 1) {
                // Tagihan tertinggi dulu (DESC)
                lebihCocok = daftarPeringkat[j].totalTagihan > daftarPeringkat[targetIdx].totalTagihan;
            } else {
                // Terhemat: total pemakaian terkecil dulu (ASC)
                lebihCocok = daftarPeringkat[j].totalPemakaian < daftarPeringkat[targetIdx].totalPemakaian;
            }

            if (lebihCocok) {
                targetIdx = j;
            }
        }

        if (targetIdx != i) {
            DataPeringkat temp = daftarPeringkat[i];
            daftarPeringkat[i] = daftarPeringkat[targetIdx];
            daftarPeringkat[targetIdx] = temp;
        }
    }

    // ==================== 4. UI BAGIAN ATAS (STATISTIK) ====================
    auto layoutAtasAnalisis = std::make_shared<cpptui::Horizontal>();
    layoutAtasAnalisis->fixed_height = 11;

    // Box Kiri: Statistik Global
    auto boxStatGlobal = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
    boxStatGlobal->set_title(" Statistik Keseluruhan ", cpptui::Alignment::Left);
    boxStatGlobal->set_color(cpptui::Color(75, 92, 116));

    auto contentStatGlobal = std::make_shared<cpptui::Vertical>();
    cpptui::StyledText teksStatGlobal;
    teksStatGlobal
        .add("Pelanggan Aktif / Total : ").bold(std::to_string(jumlahPeringkat) + " / " + std::to_string(jumlahTotalData) + "\n")
        .add("Total Pemakaian Air     : ").bold(std::format("{:.2f}", totalSemuaAir) + " m³\n")
        .add("Rata-rata / Pencatatan  : ").bold(std::format("{:.2f}", rataGlobalAir) + " m³\n")
        .add("Total Akumulasi Tagihan : ").colored_bold(formatRupiah(totalSemuaTagihan) + "\n", cpptui::Color(125, 185, 242))
        .add("--------------------------------------------\n")
        .add("Sebaran : ")
        .colored_bold("Hemat " + std::to_string(countHemat), cpptui::Color(86, 204, 138))
        .add(" | ")
        .colored_bold("Normal " + std::to_string(countNormal), cpptui::Color(240, 192, 85))
        .add(" | ")
        .colored_bold("Boros " + std::to_string(countBoros), cpptui::Color(242, 118, 124));

    auto labelStatGlobal = std::make_shared<cpptui::Static>(teksStatGlobal);
    labelStatGlobal->fixed_height = 7;
    contentStatGlobal->add(labelStatGlobal);
    boxStatGlobal->add(contentStatGlobal);

    // Box Kanan: Analisis per Golongan
    auto boxStatGolongan = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
    boxStatGolongan->set_title(" Rata-Rata per Golongan ", cpptui::Alignment::Left);
    boxStatGolongan->set_color(cpptui::Color(75, 92, 116));

    auto contentStatGolongan = std::make_shared<cpptui::Vertical>();
    const std::string namaGol[4] = {"", "Gol. 1 (Rumah Tangga)", "Gol. 2 (Usaha/Niaga) ", "Gol. 3 (Industri)    "};

    cpptui::StyledText teksGolongan;
    for (int g = 1; g <= 3; g++) {
        double rataGol = (catatanGol[g] > 0) ? (airGol[g] / catatanGol[g]) : 0.0;
        teksGolongan
            .colored_bold(namaGol[g], cpptui::Color(125, 185, 242))
            .add("\n")
            .add("  Avg: " + std::format("{:.2f}", rataGol) + " m³ (" + std::to_string(catatanGol[g]) + " cat.) | " + formatRupiah(tagihanGol[g]) + "\n");
    }

    auto labelStatGolongan = std::make_shared<cpptui::Static>(teksGolongan);
    labelStatGolongan->fixed_height = 7;
    contentStatGolongan->add(labelStatGolongan);
    boxStatGolongan->add(contentStatGolongan);

    layoutAtasAnalisis->add(boxStatGlobal);
    layoutAtasAnalisis->add(boxStatGolongan);

    // ==================== 5. BARIS TOMBOL MODE URUTAN ====================
    auto barisModeSort = std::make_shared<cpptui::Horizontal>();
    barisModeSort->fixed_height = 1;

    auto labelMode = std::make_shared<cpptui::Label>("Urutkan Peringkat : ");
    labelMode->fixed_width = 21;
    labelMode->fg_color = cpptui::Color(148, 163, 184);

    auto btnTerboros = std::make_shared<cpptui::Button>(
        modeSort == 0 ? "[*] Terboros (m³)" : "Terboros (m³)",
        []() { modeSort = 0; analisisPeringkat(); }
    );
    btnTerboros->fixed_width = 21;
    btnTerboros->bg_color = (modeSort == 0) ? cpptui::Color(127, 45, 56) : cpptui::Color(30, 41, 59);
    btnTerboros->text_color = (modeSort == 0) ? cpptui::Color(242, 158, 158) : cpptui::Color(226, 232, 240);

    auto sp1 = std::make_shared<cpptui::Label>("");
    sp1->fixed_width = 2;

    auto btnTagihan = std::make_shared<cpptui::Button>(
        modeSort == 1 ? "[*] Tagihan Tertinggi" : "Tagihan Tertinggi",
        []() { modeSort = 1; analisisPeringkat(); }
    );
    btnTagihan->fixed_width = 24;
    btnTagihan->bg_color = (modeSort == 1) ? cpptui::Color(38, 78, 134) : cpptui::Color(30, 41, 59);
    btnTagihan->text_color = (modeSort == 1) ? cpptui::Color(125, 185, 242) : cpptui::Color(226, 232, 240);

    auto sp2 = std::make_shared<cpptui::Label>("");
    sp2->fixed_width = 2;

    auto btnTerhemat = std::make_shared<cpptui::Button>(
        modeSort == 2 ? "[*] Terhemat (m³)" : "Terhemat (m³)",
        []() { modeSort = 2; analisisPeringkat(); }
    );
    btnTerhemat->fixed_width = 21;
    btnTerhemat->bg_color = (modeSort == 2) ? cpptui::Color(28, 92, 62) : cpptui::Color(30, 41, 59);
    btnTerhemat->text_color = (modeSort == 2) ? cpptui::Color(86, 204, 138) : cpptui::Color(226, 232, 240);

    barisModeSort->add(labelMode);
    barisModeSort->add(btnTerboros);
    barisModeSort->add(sp1);
    barisModeSort->add(btnTagihan);
    barisModeSort->add(sp2);
    barisModeSort->add(btnTerhemat);

    // ==================== 6. UI BAGIAN BAWAH (LEADERBOARD PERINGKAT) ====================
    auto boxPeringkat = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
    std::string judulPeringkat = (modeSort == 0)
        ? " Peringkat Pelanggan Terboros (Selection Sort DESC) "
        : (modeSort == 1 ? " Peringkat Tagihan Tertinggi (Selection Sort DESC) "
                         : " Peringkat Pelanggan Terhemat (Selection Sort ASC) ");
    boxPeringkat->set_title(judulPeringkat, cpptui::Alignment::Left);
    boxPeringkat->set_color(cpptui::Color(75, 92, 116));

    auto scrollPeringkat = std::make_shared<cpptui::ScrollableVertical>();
    auto listPeringkat = std::make_shared<cpptui::Vertical>();

    if (jumlahPeringkat == 0) {
        auto labelKosong = std::make_shared<cpptui::Label>(
            "Belum ada pelanggan yang memiliki catatan meter untuk diperingkatkan."
        );
        labelKosong->fg_color = cpptui::Color(148, 163, 184);
        labelKosong->fixed_height = 1;
        scrollPeringkat->add(labelKosong);
    } else {
        const int tinggiCardRank = 5;
        for (int i = 0; i < jumlahPeringkat; i++) {
            const DataPeringkat& dp = daftarPeringkat[i];
            const pelanggan& p = dataUserPelanggan[dp.indexPelanggan];

            auto cardRank = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
            cardRank->fixed_height = tinggiCardRank;
            cardRank->set_title(" Peringkat #" + std::to_string(i + 1) + " - " + p.ID + " ", cpptui::Alignment::Left);

            // Highlight Top 3
            if (i == 0) {
                cardRank->set_color(modeSort == 2 ? cpptui::Color(86, 204, 138) : cpptui::Color(242, 118, 124));
            } else if (i == 1) {
                cardRank->set_color(cpptui::Color(240, 192, 85));
            } else if (i == 2) {
                cardRank->set_color(cpptui::Color(125, 185, 242));
            } else {
                cardRank->set_color(cpptui::Color(75, 92, 116));
            }

            auto contentCard = std::make_shared<cpptui::Vertical>();

            std::string teksGol = (p.GOLONGAN == 1) ? "Rumah Tangga"
                                : (p.GOLONGAN == 2 ? "Usaha/Niaga" : "Industri");

            auto baris1 = std::make_shared<cpptui::Label>(
                p.NAMA + " | Gol. " + std::to_string(p.GOLONGAN) + " (" + teksGol + ") | " + p.LOKASI
            );
            baris1->fixed_height = 1;
            baris1->fg_color = cpptui::Color(147, 197, 253);

            auto baris2 = std::make_shared<cpptui::Label>(
                "Total Pakai: " + std::format("{:.2f}", dp.totalPemakaian) + " m³" +
                " | Avg: " + std::format("{:.2f}", dp.rataPemakaian) + " m³/bln" +
                " | Target: " + std::format("{:.2f}", p.TARGETBULANAN) + " m³" +
                " (" + std::to_string(dp.jumlahCatatan) + " bulan)"
            );
            baris2->fixed_height = 1;
            baris2->fg_color = cpptui::Color(226, 232, 240);

            auto warnaStatus = cpptui::Color(240, 192, 85);
            if (dp.statusTerakhir == "Hemat") {
                warnaStatus = cpptui::Color(86, 204, 138);
            } else if (dp.statusTerakhir == "Boros") {
                warnaStatus = cpptui::Color(242, 118, 124);
            }

            cpptui::StyledText teksBaris3;
            teksBaris3.add("Total Tagihan: ")
                      .colored_bold(formatRupiah(dp.totalTagihan), cpptui::Color(125, 185, 242))
                      .add(" | Status Terakhir: ")
                      .colored_bold(dp.statusTerakhir, warnaStatus);

            auto baris3 = std::make_shared<cpptui::Static>(teksBaris3);
            baris3->fixed_height = 1;

            contentCard->add(baris1);
            contentCard->add(baris2);
            contentCard->add(baris3);
            cardRank->add(contentCard);
            listPeringkat->add(cardRank);
        }

        listPeringkat->fixed_height = jumlahPeringkat * tinggiCardRank;
        scrollPeringkat->add(listPeringkat);
    }

    boxPeringkat->add(scrollPeringkat);

    // Apply ke contentKanan
    contentKanan->add(layoutAtasAnalisis);
    contentKanan->add(barisModeSort);
    contentKanan->add(boxPeringkat);
}

void simpanBacaData(){
    // Init pembersihan
    borderKanan->set_title("Simpan atau Baca Data Pelanggan");
    activePage = "simpanBacaData";
    contentKanan->clear_children();
    // Layout UI Penyimpanan
    // box simpaN;
    auto boxBorderSimpanData = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
    boxBorderSimpanData->set_title(" Simpan Data ");
    boxBorderSimpanData->set_color(cpptui::Color(86, 204, 138));
    // Content
    auto contentBoxBorderSimpanData = std::make_shared<cpptui::Vertical>();
    auto labelTotalJumlahDataSimpanData = std::make_shared<cpptui::Label>("Total Data Pelanggan : " + std::to_string(jumlahTotalData));
    labelTotalJumlahDataSimpanData->fixed_height = 1;
    labelTotalJumlahDataSimpanData->fg_color = cpptui::Color(226, 232, 240);
    auto labelTotalPencatatanDataSimpanData = std::make_shared<cpptui::Label>("Total Data Tercatat  : " + std::to_string(jumlahTotalPencatatanData));
    labelTotalPencatatanDataSimpanData->fixed_height = 1;
    auto labelTotalPendingDataSimpanData = std::make_shared<cpptui::Label>("Total Data Pending   : " + std::to_string(jumlahTotalDataOngoing));
    labelTotalPendingDataSimpanData->fixed_height = 5;
    // Yappingan peringatan
    auto judulYappingWarnSimpanData = std::make_shared<cpptui::Static>("");
    cpptui::StyledText peringatanYappingan;
    peringatanYappingan.colored_bold("[i] Informasi\n", cpptui::Color(240, 192, 85));
    judulYappingWarnSimpanData->set_text(peringatanYappingan);
    judulYappingWarnSimpanData->fixed_height = 1;
    // Paragrap yAPPINGAN
    auto paraYappinganWarnSimpanData = std::make_shared<cpptui::Paragraph>("Data pelanggan yang masih berstatus Pending maupun riwayat pencatatan meter yang belum tersimpan ke file hanya berada di memori sementara selama sesi aplikasi berjalan. Apabila aplikasi ditutup, dimuat ulang dari file, atau terjadi penghentian mendadak sebelum proses penyimpanan dijalankan, seluruh perubahan data yang masih pending dan belum tercatat ke file tidak akan ikut tersimpan secara permanen. Pastikan Anda melakukan pencatatan meter yang diperlukan dan menekan tombol simpan agar data pelanggan maupun riwayat tagihan tersimpan aman ke dalam file.");
    paraYappinganWarnSimpanData->word_wrap = true;
    paraYappinganWarnSimpanData->fixed_width = 150;
    paraYappinganWarnSimpanData->fg_color = cpptui::Color(148, 163, 184);
    // bUTTON SIMpan data
    auto buttonSimpanData = std::make_shared<cpptui::Button>("Simpan Data ->",[=](){
        bool ok = simpanKeFile();
        if (ok) {
            statusSaveData = true;
            refreshSidebarSummary();
        }
        // Dialog
        auto dialog = std::make_shared<cpptui::Dialog>(&menu, cpptui::BorderStyle::Rounded);
        dialog->width=56;
        dialog->height=7;
        dialog->modal = true;
        dialog->set_color(ok ? cpptui::Color(86, 204, 138) : cpptui::Color(242, 118, 124));
        dialog->set_title(ok ? " Success " : " Error ");
        auto contentDialog = std::make_shared<cpptui::Vertical>();
        auto labelDialog = std::make_shared<cpptui::Label>(ok ? "[i] Data Stored Succesfully!" : "[E] Failed To Store Data");
        labelDialog->fg_color = ok ? cpptui::Color(86, 204, 138) : cpptui::Color(242, 118, 124);
        labelDialog->fixed_height=3;
        // Button buat ok
        auto buttonDialog = std::make_shared<cpptui::Button>(ok ? "Yay" : "Ok", [dialog](){
            dialog->close();
        });
        buttonDialog->fixed_width = 10;
        buttonDialog->fixed_height = 1;
        // Buat tengahin button
        auto center = std::make_shared<cpptui::Align>(cpptui::Align::H::Center,cpptui::Align::V::Center);
        center->fixed_height =1;
        center->add(buttonDialog);
        contentDialog->add(labelDialog);
        contentDialog->add(center);
        dialog->add(contentDialog);
        dialog->open();
    });
        // Layout Config Box Simpan
        contentBoxBorderSimpanData->add(labelTotalJumlahDataSimpanData);
        contentBoxBorderSimpanData->add(labelTotalPencatatanDataSimpanData);
        contentBoxBorderSimpanData->add(labelTotalPendingDataSimpanData);
        contentBoxBorderSimpanData->add(judulYappingWarnSimpanData);
        contentBoxBorderSimpanData->add(paraYappinganWarnSimpanData);
        contentBoxBorderSimpanData->add(buttonSimpanData);
        boxBorderSimpanData->add(contentBoxBorderSimpanData);
    // Box Baca
    auto boxBorderBacaData = std::make_shared<cpptui::Border>(cpptui::BorderStyle::Rounded);
    boxBorderBacaData->set_title(" Baca Data ");
    boxBorderBacaData->set_color(cpptui::Color(125, 185, 242));
    // Content
    auto contentBoxBorderBacaData = std::make_shared<cpptui::Vertical>();
    // Judul Warn
    auto judulWarnBacaData = std::make_shared<cpptui::Static>("");
    cpptui::StyledText peringatanBaca;
    peringatanBaca.colored_bold("[!] Informasi\n", cpptui::Color(125, 185, 242));
    judulWarnBacaData->set_text(peringatanBaca);
    judulWarnBacaData->fixed_height = 1;
    // Yappingan
    auto paraBacaData = std::make_shared<cpptui::Paragraph>(
        "Membaca ulang data dari file akan menimpa data pelanggan dan riwayat pencatatan yang sedang aktif di memori saat ini. Pastikan file data tersedia dan sesuai format sebelum memuat ulang."
    );
    paraBacaData->word_wrap = true;
    paraBacaData->fixed_width = 150;
    paraBacaData->fg_color = cpptui::Color(148, 163, 184);
    // Button
    auto buttonBacaData = std::make_shared<cpptui::Button>("Baca Data <-", [=]() {
        bool ok = bacaDariFile(); // sesuaikan dengan nama fungsi baca file di tools.h
        if (ok) {
            statusSaveData = true;
            refreshSidebarSummary();
            simpanBacaData(); // refresh angka jumlah data di layar
        }
        // Dialog
        auto dialog = std::make_shared<cpptui::Dialog>(&menu, cpptui::BorderStyle::Rounded);
        dialog->width = 54;
        dialog->height = 7;
        dialog->modal = true;
        dialog->set_color(ok ? cpptui::Color(86, 204, 138) : cpptui::Color(242, 118, 124));
        dialog->set_title(ok ? " Success " : " Error ");
        // ContentDIalogi
        auto contentDialog = std::make_shared<cpptui::Vertical>();
        auto labelDialog = std::make_shared<cpptui::Label>(
            ok ? "[i] Data Loaded Successfully!" : "[E] Failed To Read Data File"
        );
        labelDialog->fg_color = ok ? cpptui::Color(86, 204, 138) : cpptui::Color(242, 118, 124);
        labelDialog->fixed_height = 3;
        // Button Dialog
        auto buttonDialog = std::make_shared<cpptui::Button>(ok ? "Yay" : "Ok", [dialog]() {
            dialog->close();
        });
        buttonDialog->fixed_width = 10;
        buttonDialog->fixed_height = 1;
        // Buat negnahin ok
        auto center = std::make_shared<cpptui::Align>(cpptui::Align::H::Center, cpptui::Align::V::Center);
        center->fixed_height = 1;
        center->add(buttonDialog);
        // Layout Config Dialog
        contentDialog->add(labelDialog);
        contentDialog->add(center);
        dialog->add(contentDialog);
        dialog->open();
    });
    // Layout Config SImpan vaca data
    contentBoxBorderBacaData->add(judulWarnBacaData);
    contentBoxBorderBacaData->add(paraBacaData);
    contentBoxBorderBacaData->add(buttonBacaData);
    boxBorderBacaData->add(contentBoxBorderBacaData);
    contentKanan->add(boxBorderSimpanData);
    contentKanan->add(boxBorderBacaData);
}

void keluar() {
    // DIALOG Keluar
    auto dialogKeluar = std::make_shared<cpptui::Dialog>(&menu, cpptui::BorderStyle::Rounded);
    dialogKeluar->width = 58;
    dialogKeluar->height = statusSaveData ? 8 : 10;
    dialogKeluar->modal = true;
    dialogKeluar->set_title(" Konfirmasi Keluar ");
    dialogKeluar->set_color(statusSaveData ? cpptui::Color(125, 185, 242) : cpptui::Color(240, 192, 85));
    // COntent dialog
    auto contentDialog = std::make_shared<cpptui::Vertical>();
    // Label
    auto labelPesan = std::make_shared<cpptui::Paragraph>(statusSaveData ? "Apakah Anda yakin ingin keluar" : "[!] Masih ada data/perubahan yang belum tersimpan ke file. Keluar sekarang?");
    labelPesan->word_wrap = true;
    labelPesan->fixed_height = statusSaveData ? 5 : 7;
    labelPesan->fg_color = statusSaveData ? cpptui::Color(226, 232, 240) : cpptui::Color(240, 192, 85);
    auto barisTombol = std::make_shared<cpptui::Horizontal>();
    // Button
    auto buttonBatal = std::make_shared<cpptui::Button>("Batal", [dialogKeluar]() {
        dialogKeluar->close();
        homeMenu();
    });
    buttonBatal->bg_color = cpptui::Color(42, 54, 74);
    buttonBatal->hover_color = cpptui::Color(62, 78, 104);
    buttonBatal->focus_color = cpptui::Color(125, 185, 242);
    if (!statusSaveData) {
        auto buttonSimpanKeluar = std::make_shared<cpptui::Button>("Simpan & Keluar", [=]() {
            if (simpanKeFile()) {
                statusSaveData = true;
                refreshSidebarSummary();
                std::exit(0);
            }
            dialogKeluar->close();
            simpanBacaData();
        });
        buttonSimpanKeluar->bg_color = cpptui::Color(38, 78, 134);
        buttonSimpanKeluar->text_color = cpptui::Color(86, 204, 138);
        buttonSimpanKeluar->hover_color = cpptui::Color(52, 102, 170);
        buttonSimpanKeluar->focus_color = cpptui::Color(86, 204, 138);
        barisTombol->add(buttonSimpanKeluar);
    }
    auto buttonKeluarSaja = std::make_shared<cpptui::Button>(statusSaveData ? "Keluar" : "Keluar Saja", []() {
        std::exit(0);
    });
    buttonKeluarSaja->bg_color = cpptui::Color(127, 45, 56);
    buttonKeluarSaja->text_color = cpptui::Color(242, 158, 158);
    buttonKeluarSaja->hover_color = cpptui::Color(185, 62, 72);
    buttonKeluarSaja->focus_color = cpptui::Color(242, 118, 124);
    // Layout config
    barisTombol->add(buttonBatal);
    barisTombol->add(buttonKeluarSaja);
    auto centeredTombol = std::make_shared<cpptui::Align>(cpptui::Align::H::Center, cpptui::Align::V::Center);
    centeredTombol->add(barisTombol);
    contentDialog->add(labelPesan);
    contentDialog->add(centeredTombol);
    dialogKeluar->add(contentDialog);
    dialogKeluar->open();
}

void homeMenu(){
    if (activePage == "Home") return;
    activePage = "Home";
    // Border Kanan
    // Ada Di global
    contentKanan->clear_children();
    borderKanan->set_title("Home");
    borderKanan->set_color(cpptui::Color(132, 166, 206));
        // ContentKanan
        cpptui::StyledText greeterStyle;
        greeterStyle.bold("Selamat Datang Di Super App PT. Suiton Segar");
        auto greeter = std::make_shared<cpptui::Label>(greeterStyle);
        greeter->fixed_width = 45;
        greeter->fixed_height = 1;
        greeter->fg_color = cpptui::Color(147, 197, 253);
        auto desc = std::make_shared<cpptui::Paragraph>("Silahkan pilih menu yang ada di samping");
        desc->fixed_width = 40;
        desc->fixed_height = 1;
        desc->fg_color = cpptui::Color(148, 163, 184);
        auto centered = std::make_shared<cpptui::Align>(cpptui::Align::H::Center, cpptui::Align::V::Center); // Buat nengahin
        auto boxGreeter = std::make_shared<cpptui::Vertical>();
        boxGreeter->fixed_width = 45;
        boxGreeter->fixed_height = 2;
        // Layer Config (Content Kanan Border Kanan);
        boxGreeter->add(greeter);
        boxGreeter->add(desc);
        centered->add(boxGreeter);
        contentKanan->add(centered);
}

int main(){
    bacaDariFile();
    drawMenu();
    return 0;
}