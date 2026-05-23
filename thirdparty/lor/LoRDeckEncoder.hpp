#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cstdint>
#include <stdexcept>

namespace LoR {
    struct CardCodeAndCount {
        std::string cardCode;
        int count;
    };

    class DeckEncoder {
    private:
        static const std::string BASE32_ALPHABET;
        
        static std::vector<uint8_t> decodeBase32(const std::string& input) {
            std::vector<uint8_t> result;
            uint32_t buffer = 0;
            int bitsLeft = 0;
            for (char c : input) {
                if (c == ' ' || c == '-') continue;
                size_t val = BASE32_ALPHABET.find(std::toupper(c));
                if (val == std::string::npos) throw std::invalid_argument("Invalid Base32 character");
                buffer = (buffer << 5) | (val & 31);
                bitsLeft += 5;
                if (bitsLeft >= 8) {
                    result.push_back(static_cast<uint8_t>((buffer >> (bitsLeft - 8)) & 255));
                    bitsLeft -= 8;
                }
            }
            return result;
        }

        static std::string encodeBase32(const std::vector<uint8_t>& bytes) {
            std::string result;
            uint32_t buffer = 0;
            int bitsLeft = 0;
            for (uint8_t b : bytes) {
                buffer = (buffer << 8) | b;
                bitsLeft += 8;
                while (bitsLeft >= 5) {
                    result.push_back(BASE32_ALPHABET[(buffer >> (bitsLeft - 5)) & 31]);
                    bitsLeft -= 5;
                }
            }
            if (bitsLeft > 0) {
                result.push_back(BASE32_ALPHABET[(buffer << (5 - bitsLeft)) & 31]);
            }
            return result;
        }

        static void encodeVarint(uint32_t value, std::vector<uint8_t>& output) {
            do {
                uint8_t byte = static_cast<uint8_t>(value & 0x7F);
                value >>= 7;
                if (value > 0) byte |= 0x80;
                output.push_back(byte);
            } while (value > 0);
        }

        struct GroupedCards {
            int set;
            std::string region;
            std::vector<int> cardNumbers;
        };

        // Returns the faction integer ID per Riot's official spec
        static int getFactionId(const std::string& regStr) {
            if (regStr == "DE") return 0;   // Demacia
            if (regStr == "FR") return 1;   // Freljord
            if (regStr == "IO") return 2;   // Ionia
            if (regStr == "NX") return 3;   // Noxus
            if (regStr == "PZ") return 4;   // Piltover & Zaun
            if (regStr == "SI") return 5;   // Shadow Isles
            if (regStr == "BW") return 6;   // Bilgewater
            if (regStr == "SH") return 7;   // Shurima
            if (regStr == "MT") return 9;   // Mount Targon (NOT 8)
            if (regStr == "BC") return 10;  // Bandle City
            if (regStr == "RU") return 12;  // Runeterra Origins
            throw std::runtime_error("Unknown region code prefix encountered: " + regStr);
        }

        // Returns the minimum library version required to encode a given faction
        static int getFactionMinVersion(const std::string& regStr) {
            if (regStr == "DE" || regStr == "FR" || regStr == "IO" ||
                regStr == "NX" || regStr == "PZ" || regStr == "SI") return 1;
            if (regStr == "BW" || regStr == "MT") return 2;
            if (regStr == "SH") return 3;
            if (regStr == "BC") return 4;
            if (regStr == "RU") return 5;
            return 1;
        }

        static void encodeGroup(const std::vector<CardCodeAndCount>& cards, std::vector<uint8_t>& bytes) {
            std::unordered_map<std::string, std::vector<CardCodeAndCount>> groups;
            for (const auto& c : cards) {
                std::string prefix = c.cardCode.substr(0, 4); // e.g. "01IO"
                groups[prefix].push_back(c);
            }

            std::vector<std::string> sortedPrefixes;
            for (const auto& [prefix, _] : groups) sortedPrefixes.push_back(prefix);
            std::sort(sortedPrefixes.begin(), sortedPrefixes.end());

            encodeVarint(static_cast<uint32_t>(sortedPrefixes.size()), bytes);

            for (const auto& prefix : sortedPrefixes) {
                auto groupCards = groups[prefix];
                std::sort(groupCards.begin(), groupCards.end(), [](const CardCodeAndCount& a, const CardCodeAndCount& b) {
                    return a.cardCode < b.cardCode;
                });

                encodeVarint(static_cast<uint32_t>(groupCards.size()), bytes);
                encodeVarint(static_cast<uint32_t>(std::stoi(prefix.substr(0, 2))), bytes);

                std::string regStr = prefix.substr(2, 2);
                encodeVarint(static_cast<uint32_t>(getFactionId(regStr)), bytes);

                for (const auto& c : groupCards) {
                    encodeVarint(static_cast<uint32_t>(std::stoi(c.cardCode.substr(4, 3))), bytes);
                }
            }
        }

    public:
        static std::string encode(const std::vector<CardCodeAndCount>& deck) {
            std::vector<uint8_t> bytes;

            // Determine the minimum version needed based on factions present in deck
            int minVersion = 1;
            for (const auto& c : deck) {
                if (c.cardCode.size() >= 4) {
                    std::string regStr = c.cardCode.substr(2, 2);
                    int v = getFactionMinVersion(regStr);
                    if (v > minVersion) minVersion = v;
                }
            }

            // Format=1 (high nibble), Version=minVersion (low nibble)
            bytes.push_back(static_cast<uint8_t>((1 << 4) | (minVersion & 0xF)));

            std::vector<CardCodeAndCount> copies3, copies2, copies1;
            for (const auto& c : deck) {
                if (c.count == 3) copies3.push_back(c);
                else if (c.count == 2) copies2.push_back(c);
                else if (c.count == 1) copies1.push_back(c);
            }

            encodeGroup(copies3, bytes);
            encodeGroup(copies2, bytes);
            encodeGroup(copies1, bytes);

            return encodeBase32(bytes);
        }
    };

    inline const std::string DeckEncoder::BASE32_ALPHABET = "ABCDEFGHIJKLMNOPQRSTUVWXYZ234567";
}