#include "Coords.h"

#include <ranges>

Coords::Coords(string id) {
        searchedId = std::move(id);

        duplicates["BGW"] = "MKG";
        duplicates["BNDB"] = "GCMKTV";
        duplicates["CCHVQ"] = "GBNCQC";
        duplicates["CHDP"] = "DVPCB";
        duplicates["CJJDQ"] = "QSK";
        duplicates["CKFSK"] = "DPKS";
        duplicates["CKP"] = "TBBHQ";
        duplicates["CTJN"] = "QPWTFQ";
        duplicates["DC"] = "KV";
        duplicates["DDCC"] = "SQTRF";
        duplicates["DMBFH"] = "CRGPT";
        duplicates["DVPCB"] = "DF";
        duplicates["FGN"] = "QBT";
        duplicates["GGCWN"] = "DJRVR";
        duplicates["GGRRRC"] = "HB";
        duplicates["GJ"] = "KCW";
        duplicates["GNRWBJ"] = "JJMQT";
        duplicates["GPSPM"] = "FDWG";
        duplicates["GR"] = "FCBHJS";
        duplicates["GRMDM"] = "KCWKTM";
        duplicates["HFFNK"] = "TCKDS";
        duplicates["HFWBPD"] = "GRMDM";
        duplicates["HGRNQ"] = "MGJHHG";
        duplicates["HPSFVD"] = "QSK";
        duplicates["HR"] = "VCRKK";
        duplicates["JDPH"] = "QFHK";
        duplicates["JGBM"] = "SCKB";
        duplicates["JNTH"] = "CQCNJG";
        duplicates["JPFC"] = "KH";
        duplicates["JVBVM"] = "KRD";
        duplicates["KGH"] = "FNK";
        duplicates["KMGMR"] = "WVWG";
        duplicates["KV"] = "TPMRT";
        duplicates["KVMS"] = "JVBVM";
        duplicates["MDTCNN"] = "PSBC";
        duplicates["NDQCGR"] = "VJ";
        duplicates["NGRPNJ"] = "CCHVQ";
        duplicates["NJRTH"] = "WH";
        duplicates["NTCSPC"] = "PFK";
        duplicates["PGW"] = "QR";
        duplicates["PTKK"] = "RM";
        duplicates["Q"] = "KRD";
        duplicates["QFKF"] = "PRDJH";
        duplicates["QNDC"] = "STCRK";
        duplicates["QPNS"] = "QNDC";
        duplicates["QTW"] = "FCB";
        duplicates["RCGTQJ"] = "GRMFGF";
        duplicates["RDCPQT"] = "FNK";
        duplicates["RKR"] = "CPS";
        duplicates["RPMQG"] = "JFD";
        duplicates["RSFBHM"] = "HVGH";
        duplicates["SJRDT"] = "WBTH";
        duplicates["SMMD"] = "HV";
        duplicates["SNP"] = "TTQB";
        duplicates["SNSF"] = "SSGFF";
        duplicates["TCKDS"] = "PVQ";
        duplicates["TCQMKK"] = "JTVKVD";
        duplicates["TDF"] = "SNP";
        duplicates["TFRQJ"] = "FWGCF";
        duplicates["TQKN"] = "VB";
        duplicates["TR"] = "TT";
        duplicates["TSSQM"] = "HQ";
        duplicates["VB"] = "HS";
        duplicates["VJ"] = "GJPVDH";
        duplicates["VNFP"] = "WC";
        duplicates["WF"] = "QDDQTC";
        duplicates["WHM"] = "DDCC";
        duplicates["WQ"] = "TJNNBV";
        duplicates["WQRT"] = "DDKWG";
        duplicates["WWFG"] = "X";


}

void Coords::removeDuplicates() {
        bool done = false;
        while (!done) {
                vector<string> toDelete;
                done = true;
                for (const string& key: items | views::keys) {
                        if (duplicates.contains(key)) {
                                done = false;
                                toDelete.push_back(key);
                        }
                        auto& coord = items[key];
                        if (auto* middle = std::get_if<MiddleCoord>(&coord)) {
                                if (duplicates.contains(middle->relativeId1)) {
                                        middle->relativeId1 = duplicates[middle->relativeId1];
                                        done = false;
                                }
                                if (duplicates.contains(middle->relativeId2)) {
                                        middle->relativeId2 = duplicates[middle->relativeId2];
                                        done = false;
                                }
                        } else if (auto* relative = std::get_if<RelativeCoord>(&coord)) {
                                if (duplicates.contains(relative->relativeId1)) {
                                        relative->relativeId1 = duplicates[relative->relativeId1];
                                        done = false;
                                }
                        }
                }
                for (string key : toDelete) {
                        items[duplicates[key]] = items[key];
                        items.erase(key);
                }
        }
}


void Coords::addMiddle(const string& id, const string &relativeId1, const string &relativeId2) {
        items[id] = MiddleCoord{relativeId1, relativeId2};
}

void Coords::addRelative(const string& id, const int x, const int y, const string &relativeId) {
        items[id] = RelativeCoord{x, y, relativeId};
}

void Coords::addKnown(const string& id, const int x, const int y) {
        items[id] = Position{x, y};
}

Position Coords::getCoords(const string& id) {
        if (!items.contains(id)) {
                cout << "stopped at missing ID: " << id << endl;
                return {0,0};
        }
        const auto& coord = items[id];
        if (const auto* middle = std::get_if<MiddleCoord>(&coord)) {
                auto [x1, y1] = getCoords(middle->relativeId1);
                auto [x2, y2] = getCoords(middle->relativeId2);
                return {(x1+x2)/2, (y1+y2)/2};
        } if (const auto* relative = std::get_if<RelativeCoord>(&coord)) {
                auto [x1, y1] = getCoords(relative->relativeId1);
                return {x1 + relative->x, y1 + relative->y};
        } if (const auto* position = std::get_if<Position>(&coord)) {
                return {position->x, position->y};
        }
        return {-1, -1};
}