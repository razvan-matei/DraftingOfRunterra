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
                
                // Static mapping for region string abbreviations to core indices
                std::string regStr = prefix.substr(2, 2);
                static std::vector<std::string> regions = {"DE", "FR", "IO", "NX", "PZ", "SI", "BW", "MT", "SH", "BC", "RU"};
                auto it = std::find(regions.begin(), regions.end(), regStr);
                int regionId = (it != regions.end()) ? static_cast<int>(std::distance(regions.begin(), it)) : 0;
                
                encodeVarint(static_cast<uint32_t>(regionId), bytes);

                for (const auto& c : groupCards) {
                    encodeVarint(static_cast<uint32_t>(std::stoi(c.cardCode.substr(4, 3))), bytes);
                }
            }
        }

    public:
        static std::string encode(const std::vector<CardCodeAndCount>& deck) {
            std::vector<uint8_t> bytes;
            
            // Format 1, Version 5 wrapper (covers standard modern dynamic set formatting rules)
            bytes.push_back(0x15); 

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