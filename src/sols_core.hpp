#pragma once
#include <vector>
#include <string>
#include <random>
#include <algorithm>
#include <map>

struct Word { std::string name; long long rarity; };
    
    class SolsCore
    {
    private:
        std::vector<Word> pool;
        std::mt19937_64 rng{std::random_device{}()};
        std::map<std::string, int> inventory;

        int heavenly_potions = 0;
        int godlike_potions = 0;
        double active_potion_luck = 0.0; // Удача от выпитого зелья на следующий бросок

        int roll_count = 0;

        double get_total_luck() {
        double base = 1.0 + active_potion_luck;
        if (roll_count % 10 == 0) return base * 2.0;
        return base;
    }


    public:
                SolsCore() {
            // --- 100,000,000+ ---
            pool.push_back({"Equinox", 2500000000LL});
            pool.push_back({"Luminosity", 1200000000LL});
            pool.push_back({"Pixelation", 1073741824LL});
            pool.push_back({"Aegis", 825000000});
            pool.push_back({"Ruins", 500000000});
            pool.push_back({"Sovereign", 750000000});
            pool.push_back({"Matrix_Overdrive", 503000000});
            pool.push_back({"Apostolos", 444000000});
            pool.push_back({"Gargantua", 430000000});
            pool.push_back({"Abyssal_Hunter", 400000000});
            pool.push_back({"Bloodlust", 300000000});
            pool.push_back({"Overture_History", 300000000});
            pool.push_back({"Atlas", 360000000});
            pool.push_back({"Archangel", 250000000});
            pool.push_back({"Overture", 150000000});
            pool.push_back({"Symphony", 175000000});
            pool.push_back({"Impeached", 200000000});
            pool.push_back({"Starscourge_Radiant", 100000000});

            // --- 1,000,000 - 99,999,999 ---
            pool.push_back({"Chromatic_Genesis", 99999999});
            pool.push_back({"Flying_Dutchman", 80000000});
            pool.push_back({"Exotic_Apex", 49999500});
            pool.push_back({"Matrix", 50000000});
            pool.push_back({"Overseer", 45000000});
            pool.push_back({"Ethereal", 35000000});
            pool.push_back({"Arcane_Dark", 30000000});
            pool.push_back({"Chromatic", 20000000});
            pool.push_back({"Sirius", 14000000});
            pool.push_back({"Starscourge", 10000000});
            pool.push_back({"Sailor", 12000000});
            pool.push_back({"Arcane_Legacy", 15000000});
            pool.push_back({"Hurricane", 13500000});
            pool.push_back({"Twilight", 6000000});
            pool.push_back({"Hades", 6666666});
            pool.push_back({"Hyper_Volt", 7500000});
            pool.push_back({"Poseidon", 4000000});
            pool.push_back({"Zeus", 4500000});
            pool.push_back({"Solar_Solstice", 5000000});
            pool.push_back({"Lunar_Full_Moon", 5000000});
            pool.push_back({"Galaxy", 5000000});
            pool.push_back({"Virtual", 2500000});
            pool.push_back({"Unbound", 2000000});
            pool.push_back({"Gravitational", 2000000});
            pool.push_back({"Bounded", 200000});
            pool.push_back({"Arcane", 1000000});
            pool.push_back({"Astral", 1336000});

            // --- 10,000 - 999,999 ---
            pool.push_back({"Kyawthuite", 850000});
            pool.push_back({"Undefined", 1111111});
            pool.push_back({"Celestial", 350000});
            pool.push_back({"Exotic", 99999});
            pool.push_back({"Jade", 125000});
            pool.push_back({"Aether", 180000});
            pool.push_back({"Comet", 120000});
            pool.push_back({"Permafrost", 73500});
            pool.push_back({"Stormal", 90000});
            pool.push_back({"Nautilus", 70000});
            pool.push_back({"Hazard_Rays", 70000});
            pool.push_back({"Flushed_Lobotomy", 69000});
            pool.push_back({"Twilight_Iridescent_Memory", 60000000});
            pool.push_back({"Diaboli_Void", 100400});
            pool.push_back({"Undead_Devil", 120000});
            pool.push_back({"Lunar", 50000});
            pool.push_back({"Solar", 50000});
            pool.push_back({"Flushed", 6900});
            pool.push_back({"Undead", 12000});
            pool.push_back({"Corrosive", 12000});
            pool.push_back({"Rage_Heated", 12800});
            pool.push_back({"Leak", 14000});
            pool.push_back({"Powered", 16384});
            pool.push_back({"Aquatic", 40000});
            pool.push_back({"Nihility", 9000});

            // --- 2 - 9,999 ---
            pool.push_back({"Starlight", 50000});
            pool.push_back({"Hazard", 7000});
            pool.push_back({"Quartz", 8192});
            pool.push_back({"Lost_Soul", 9200});
            pool.push_back({"Player", 3000});
            pool.push_back({" Sidereum", 4096});
            pool.push_back({"Bleeding", 4444});
            pool.push_back({"ash", 2300});
            pool.push_back({"Magnetic", 2048});
            pool.push_back({"Glock", 1700});
            pool.push_back({"Atomic", 1180});
            pool.push_back({"Hydrogen", 1111});
            pool.push_back({"Precious", 1024});
            pool.push_back({"Penumbra", 1010});
            pool.push_back({"Umbra", 1010});
            pool.push_back({"Diaboli", 1004});
            pool.push_back({"Aquamarine", 900});
            pool.push_back({"Wind", 900});
            pool.push_back({"Sapphire", 800});
            pool.push_back({"Jackpot", 777});
            pool.push_back({"Ink", 700});
            pool.push_back({"Gilded", 512});
            pool.push_back({"Emerald", 500});
            pool.push_back({"Forbidden", 403});
            pool.push_back({"Ruby", 350});
            pool.push_back({"Topaz", 150});
            pool.push_back({"Rage", 128});
            pool.push_back({"Dizzy", 123});
            pool.push_back({"Crystallized", 64});
            pool.push_back({"Divinus", 32});
            pool.push_back({"Rare", 16});
            pool.push_back({"Natural", 8});
            pool.push_back({"Good", 5});
            pool.push_back({"Uncommon", 4});
            pool.push_back({"Common", 2});

            std::sort(pool.begin(), pool.end(), [](const Word& a, const Word& b) {
                return a.rarity > b.rarity;
            });
        }
            Word roll() 
        {
            roll_count ++;

            if (roll_count % 100 == 0) heavenly_potions++;
            if (roll_count % 1000 == 0) godlike_potions++;

            double luck = get_total_luck();
            for (const auto& word : pool) 
            {
                long long current_rarity = std::max(1LL, static_cast<long long>(word.rarity / luck));
                std::uniform_int_distribution<long long> dist(1, current_rarity);
                if (dist(rng) == 1) 
                {
                    inventory[word.name]++;
                    active_potion_luck = 0.0;
                    return word;
                }
            }
            inventory[pool.back().name]++;
            active_potion_luck = 0.0;
            return pool.back();
        }

        std::string export_save_data() const {
        std::string out = std::to_string(roll_count) + " " + std::to_string(heavenly_potions) + " " + std::to_string(godlike_potions) + "\n";
        for (const auto& item : inventory) {
            out += item.first + " " + std::to_string(item.second) + "\n";
        }
        return out;
    }

        void import_save_data(const std::string& data) {
        size_t pos = data.find('\n');
        if (pos == std::string::npos) return;
        
        std::string header = data.substr(0, pos);
        if (header.empty()) return;

        size_t sp1 = header.find(' ');
        if (sp1 == std::string::npos) {
            roll_count = std::stoi(header);
        } else {
            roll_count = std::stoi(header.substr(0, sp1));
            size_t sp2 = header.find(' ', sp1 + 1);
            if (sp2 != std::string::npos) {
                heavenly_potions = std::stoi(header.substr(sp1 + 1, sp2 - sp1 - 1));
                godlike_potions = std::stoi(header.substr(sp2 + 1));
            }
        }
        inventory.clear();
        
        size_t start = pos + 1;
        while (start < data.size()) {
            size_t end = data.find('\n', start);
            if (end == std::string::npos) break;
            
            std::string line = data.substr(start, end - start);
            size_t space = line.find(' ');
            if (space != std::string::npos) {
                std::string word_name = line.substr(0, space);
                int count = std::stoi(line.substr(space + 1));
                inventory[word_name] = count;
            }
            start = end + 1;
        }
    }

    int get_roll_count() const {return roll_count;}
   
    void reset_game() {
    inventory.clear();
    roll_count = 0;
    }

        std::string get_random_preview() {
        double luck = get_total_luck();
        for (const auto& word : pool) {
            long long current_rarity = std::max(1LL, static_cast<long long>(word.rarity / luck));
            std::uniform_int_distribution<long long> dist(1, current_rarity);
            if (dist(rng) == 1) {
                return word.name;
            }
        }
        return pool.back().name;
    }

    const std::map<std::string, int>& get_inventory() const {
    return inventory;
}

const std::vector<Word>& get_pool() const {
    return pool;
}

bool use_heavenly() {
    if (heavenly_potions <= 0 || active_potion_luck > 0.0) return false;
    heavenly_potions--;
    active_potion_luck = 150000.0;
    return true;
}

bool use_godlike() {
    if (godlike_potions <= 0 || active_potion_luck > 0.0) return false;
    godlike_potions--;
    active_potion_luck = 400000.0;
    return true;
}

int get_heavenly_count() const { return heavenly_potions; }
int get_godlike_count() const { return godlike_potions; }
double get_active_potion_luck() const { return active_potion_luck; }

};