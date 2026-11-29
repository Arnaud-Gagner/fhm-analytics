#ifndef CSV_UTILS_H
#define CSV_UTILS_H

#include <unordered_map>

#include "Goaltender.h"
#include "Player.h"
#include "Team.h"

namespace CsvUtils
{
    void load(const char* filePath, char** buffer, size_t& size);

    void interpretTeam(std::unordered_map<i32, Team_t>& teams,
                       const char* buffer,
                       size_t size);
    void interpretTeamStats(std::unordered_map<i32, Team_t>& teams,
                            const char* buffer,
                            size_t size);

    void interpretMaster(const std::unordered_map<i32, Team_t>& teams,
                         std::unordered_map<u32, Player_t>& players,
                         const char* buffer,
                         size_t size);
    void interpretRatings(std::unordered_map<u32, Player_t>& players,
                          const char* buffer,
                          size_t size);
    void interpretStats(std::unordered_map<u32, Player_t>& players,
                        const char* buffer,
                        size_t size);

    void updatePlayerTeam(std::unordered_map<u32, Player_t>& players,
                          const char* buffer,
                          size_t size);

    void interpretGoalie(std::unordered_map<u32, Goaltender_t>& goalies,
                         const char* buffer,
                         size_t size);
};

#endif // !CSV_UTILS_H
