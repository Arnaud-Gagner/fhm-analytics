#include "CsvUtils.h"

#include <cstdio>
#include <cstdlib>

#include "wxUtils.h"

namespace
{
    bool teamLine(char* buffer, char* fields[18])
    {
        fields[0] = buffer;
        size_t fieldIndex = 0;

        for (size_t i = 0; i < 512; ++i) {
            if (buffer[i] == '\n' || buffer[i] == '\0') {
                buffer[i] = '\0';
                return fieldIndex == 17;
            }
            if (buffer[i] == ';' && fieldIndex <= 16) {
                buffer[i] = '\0';
                fieldIndex++;
                fields[fieldIndex] = &buffer[i + 1];
            }
            else if (buffer[i] == ';' && fieldIndex > 17) {
                buffer[i] = '\0';
                return false;
            }
        }
        return true;
    }

    void deserializeTeam(Team_t& team, char* fields[18])
    {
        team.id = atoi(fields[0]);
        team.leagueId = atoi(fields[1]);
        strncpy(team.city, fields[2], sizeof(team.city) - 1);
        strncpy(team.name, fields[3], sizeof(team.name) - 1);
        strncpy(team.abbreviation, fields[4], sizeof(team.abbreviation) - 1);
    }

    bool teamStatLine(char* buffer, char* fields[26])
    {
        fields[0] = buffer;
        size_t fieldIndex = 0;

        for (size_t i = 0; i < 512; ++i) {
            if (buffer[i] == '\n' || buffer[i] == '\0') {
                buffer[i] = '\0';
                return fieldIndex == 25;
            }
            if (buffer[i] == ';' && fieldIndex <= 24) {
                buffer[i] = '\0';
                fieldIndex++;
                fields[fieldIndex] = &buffer[i + 1];
            }
            else if (buffer[i] == ';' && fieldIndex > 25) {
                buffer[i] = '\0';
                return false;
            }
        }
        return true;
    }

    void deserializeTeamStat(Team_t& team, char* fields[26])
    {
        team.stats.gp = atoi(fields[1]);
        team.stats.gf = atoi(fields[2]);
        team.stats.ga = atoi(fields[3]);
        team.stats.sf = atoi(fields[4]);
        team.stats.sa = atoi(fields[5]);
        team.stats.faceoffPct = atof(fields[6]);
        team.stats.sb = atoi(fields[7]);
        team.stats.hit = atoi(fields[9]);
        team.stats.tka = atoi(fields[10]);
        team.stats.gva = atoi(fields[11]);
        team.stats.injuryDay = atoi(fields[12]);
        team.stats.pimPerGp = atof(fields[13]);
        team.stats.pp = atoi(fields[14]);
        team.stats.ppg = atoi(fields[15]);
        team.stats.sha = atoi(fields[16]);
        team.stats.sh = atoi(fields[17]);
        team.stats.ppa = atoi(fields[18]);
        team.stats.shg = atoi(fields[19]);
    }

    bool infoLine(char* buffer, char* fields[15])
    {
        fields[0] = buffer;
        size_t fieldIndex = 0;

        for (size_t i = 0; i < 512; ++i) {
            if (buffer[i] == '\n' || buffer[i] == '\0') {
                buffer[i] = '\0';
                return fieldIndex == 14;
            }
            if (buffer[i] == ';' && fieldIndex <= 13) {
                buffer[i] = '\0';
                fieldIndex++;
                fields[fieldIndex] = &buffer[i + 1];
            }
            else if (buffer[i] == ';' && fieldIndex > 14) {
                buffer[i] = '\0';
                return false;
            }
        }
        return true;
    }

    void deserializeInfo(Player_t& player, char* fields[15])
    {
        player.info.id = atoi(fields[0]);
        player.info.teamId = atoi(fields[1]);
        strncpy(player.info.firstName, fields[3], sizeof(player.info.firstName) - 1);
        strncpy(player.info.lastName, fields[4], sizeof(player.info.lastName) - 1);
        strncpy(player.info.birthDate, fields[8], sizeof(player.info.birthDate) - 1);
        strncpy(player.info.nationality, fields[11], sizeof(player.info.nationality) - 1);
        strncpy(player.info.secondNationality,
                fields[12],
                sizeof(player.info.secondNationality) - 1);
    }

    bool ratingsLine(char* buffer, char* fields[58])
    {
        // TODO: skips line when got all the positions data
        fields[0] = buffer;
        size_t fieldIndex = 0;

        for (size_t i = 0; i < 512; ++i) {
            if (buffer[i] == '\n' || buffer[i] == '\0') {
                buffer[i] = '\0';
                return fieldIndex == 57;
            }
            if (buffer[i] == ';' && fieldIndex <= 56) {
                buffer[i] = '\0';
                fieldIndex++;
                fields[fieldIndex] = &buffer[i + 1];
            }
            else if (buffer[i] == ';' && fieldIndex > 57) {
                buffer[i] = '\0';
                return false;
            }
        }
        return true;
    }

    void deserializeRatings(Player_t& player, char* fields[58])
    {
        player.position.g = std::atoi(fields[1]);
        player.position.ld = std::atoi(fields[2]);
        player.position.rd = std::atoi(fields[3]);
        player.position.lw = std::atoi(fields[4]);
        player.position.c = std::atoi(fields[5]);
        player.position.rw = std::atoi(fields[6]);
    }

    bool statsLine(char* buffer, char* fields[41])
    {
        fields[0] = buffer;
        size_t fieldIndex = 0;

        for (size_t i = 0; i < 512; ++i) {
            if (buffer[i] == '\n' || buffer[i] == '\0') {
                buffer[i] = '\0';
                return fieldIndex == 40;
            }
            if (buffer[i] == ';' && fieldIndex <= 39) {
                buffer[i] = '\0';
                fieldIndex++;
                fields[fieldIndex] = &buffer[i + 1];
            }
            else if (buffer[i] == ';' && fieldIndex > 40) {
                buffer[i] = '\0';
                return false;
            }
        }
        return true;
    }

    void deserializeStats(Player_t& player, char* fields[41])
    {
        player.stat.gp = atoi(fields[3]);
        player.stat.goal = atoi(fields[4]);
        player.stat.assist = atoi(fields[5]);
        player.stat.plusMinus = atoi(fields[6]);
        player.stat.pim = atoi(fields[7]);
        player.stat.ppg = atoi(fields[8]);
        player.stat.ppa = atoi(fields[9]);
        player.stat.shg = atoi(fields[10]);
        player.stat.sha = atoi(fields[11]);
        player.stat.fight = atoi(fields[12]);
        player.stat.fightWon = atoi(fields[13]);
        player.stat.hit = atoi(fields[14]);
        player.stat.gva = atoi(fields[15]);
        player.stat.tka = atoi(fields[16]);
        player.stat.sb = atoi(fields[17]);
        player.stat.shot = atoi(fields[21]);
        player.stat.toi = atoi(fields[22]);
        player.stat.pptoi = atoi(fields[23]);
        player.stat.shtoi = atoi(fields[24]);
        player.stat.pdo = atof(fields[25]);
        player.stat.gf60 = atof(fields[26]);
        player.stat.ga60 = atof(fields[27]);
        player.stat.sf60 = atof(fields[28]);
        player.stat.sa60 = atof(fields[29]);
        player.stat.cf = atof(fields[30]);
        player.stat.ca = atof(fields[31]);
        player.stat.cfPer = atof(fields[32]);
        player.stat.cfRel = atof(fields[33]);
        player.stat.gwg = atoi(fields[38]);
        player.stat.fo = atoi(fields[39]);
        player.stat.fow = atoi(fields[40]);
    }

    void deserializeGoalie(Goaltender_t& goalie, char* fields[15])
    {
        goalie.stat.gp = atoi(fields[3]);
        goalie.stat.mp = atoi(fields[4]);
        goalie.stat.shot = atoi(fields[9]);
        goalie.stat.save = atoi(fields[10]);
        goalie.stat.ga = atoi(fields[11]);
        goalie.stat.gaa = atof(fields[12]);
        goalie.stat.shutout = atoi(fields[13]);
        goalie.stat.svPct = atoi(fields[14]);
    }
}

void CsvUtils::load(const char* filePath, char** buffer, size_t& size)
{
    FILE* file = fopen(filePath, "rb");
    if (!file) {
        TERMINATE("Failed to open CSV file, verify it exists in path");
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        TERMINATE("Failed to seek CSV file");
    }

    long fileSize = ftell(file);
    if (fileSize < 0) {
        TERMINATE("Failed to determine CSV file size");
    }
    rewind(file);

    size = static_cast<size_t>(fileSize);
    *buffer = static_cast<char*>(malloc(size + 1));
    if (fread(*buffer, 1, size, file) < size) {
        TERMINATE("Failed to read CSV file.");
    }
}

void CsvUtils::interpretTeam(std::unordered_map<i32, Team_t>& teams,
                             const char* buffer,
                             size_t size)
{
    // TODO: avoid creating a copy of a line
    size_t bufferIndex = strchr(buffer, '\n') - buffer;
    bool isFileFinished = false;

    Team_t freeAgents;
    freeAgents.id = -1;
    freeAgents.leagueId = -1;
    teams.insert_or_assign(freeAgents.id, freeAgents);

    while (!isFileFinished) {
        char line[512] = {};

        const char* ptrPosition = strchr(buffer + bufferIndex, '\n') + 1;
        const char* ptrEndl = strchr(ptrPosition, '\n');
        if (!ptrEndl) {
            return;
        }
        std::memcpy(&line, ptrPosition, ptrEndl - ptrPosition + 1);
        line[511] = '\0';

        Team_t team{};
        char* fields[20] = {};
        if (teamLine(line, fields)) {
            deserializeTeam(team, fields);
            teams.insert_or_assign(team.id, std::move(team));
        }
        bufferIndex = ptrPosition - buffer;
        isFileFinished = bufferIndex + 1 >= size;
    }
}

void CsvUtils::interpretTeamStats(std::unordered_map<i32, Team_t>& teams,
                                  const char* buffer,
                                  size_t size)
{
    size_t bufferIndex = strchr(buffer, '\n') - buffer;
    bool isFileFinished = false;

    while (!isFileFinished) {
        char line[512] = {};

        const char* ptrPosition = strchr(buffer + bufferIndex, '\n') + 1;
        const char* ptrEndl = strchr(ptrPosition, '\n');
        if (!ptrEndl) {
            return;
        }
        std::memcpy(&line, ptrPosition, ptrEndl - ptrPosition + 1);
        line[511] = '\0';

        char* fields[18] = {};
        if (teamStatLine(line, fields)) {
            i32 id = std::atoi(fields[0]);
            deserializeTeamStat(teams[id], fields);
        }
        bufferIndex = ptrPosition - buffer;
        isFileFinished = bufferIndex + 1 >= size;
    }
}

void CsvUtils::interpretMaster(const std::unordered_map<i32, Team_t>& teams,
                               std::unordered_map<u32, Player_t>& players,
                               const char* buffer,
                               size_t size)
{
    // TODO: avoid creating a copy of a line
    size_t bufferIndex = strchr(buffer, '\n') - buffer;

    bool isFileFinished = false;
    while (!isFileFinished) {
        Player_t player{};
        char line[512] = {};

        const char* ptrPosition = strchr(buffer + bufferIndex, '\n') + 1;
        const char* ptrEndl = strchr(ptrPosition, '\n');
        if (!ptrEndl) {
            return;
        }
        std::memcpy(&line, ptrPosition, ptrEndl - ptrPosition + 1);
        line[511] = '\0';

        char* fields[58] = {};
        if (infoLine(line, fields)) {
            deserializeInfo(player, fields);
            player.info.leagueId = teams.at(player.info.teamId).leagueId;
            players.insert_or_assign(player.info.id, player);
        }
        bufferIndex = ptrPosition - buffer;
        isFileFinished = bufferIndex + 1 >= size;
    }
}

void CsvUtils::interpretRatings(std::unordered_map<u32, Player_t>& players,
                                const char* buffer,
                                size_t size)
{
    // TODO: avoid creating a copy of a line
    size_t bufferIndex = strchr(buffer, '\n') - buffer;

    bool isFileFinished = false;
    while (!isFileFinished) {
        char line[512] = {};

        const char* ptrPosition = strchr(buffer + bufferIndex, '\n') + 1;
        const char* ptrEndl = strchr(ptrPosition, '\n');
        if (!ptrEndl) {
            return;
        }
        std::memcpy(&line, ptrPosition, ptrEndl - ptrPosition + 1);
        line[511] = '\0';

        char* fields[58] = {};
        if (ratingsLine(line, fields)) {
            u32 id = std::atoi(fields[0]);
            deserializeRatings(players[id], fields);
        }
        bufferIndex = ptrPosition - buffer;
        isFileFinished = bufferIndex + 1 >= size;
    }
}

void CsvUtils::interpretStats(std::unordered_map<u32, Player_t>& players,
                              const char* buffer,
                              size_t size)
{
    // TODO: avoid creating a copy of a line
    size_t bufferIndex = strchr(buffer, '\n') - buffer;

    bool isFileFinished = false;
    while (!isFileFinished) {
        char line[512] = {};

        const char* ptrPosition = strchr(buffer + bufferIndex, '\n') + 1;
        const char* ptrEndl = strchr(ptrPosition, '\n');
        if (!ptrEndl) {
            return;
        }
        std::memcpy(&line, ptrPosition, ptrEndl - ptrPosition + 1);
        line[511] = '\0';

        char* fields[41] = {};
        if (statsLine(line, fields)) {
            deserializeStats(players[std::atoi(fields[0])], fields);
        }
        bufferIndex = ptrPosition - buffer;
        isFileFinished = bufferIndex + 1 >= size;
    }
}

void CsvUtils::updatePlayerTeam(std::unordered_map<u32, Player_t>& players,
                                const char* buffer,
                                size_t size)
{
    size_t bufferIndex = strchr(buffer, '\n') - buffer;

    bool isFileFinished = false;
    while (!isFileFinished) {
        char line[512] = {};

        const char* ptrPosition = strchr(buffer + bufferIndex, '\n') + 1;
        const char* ptrEndl = strchr(ptrPosition, '\n');
        if (!ptrEndl) {
            return;
        }
        std::memcpy(&line, ptrPosition, ptrEndl - ptrPosition + 1);
        line[511] = '\0';

        char* fields[58] = {};
        if (infoLine(line, fields)) {
            players[atoi(fields[0])].info.teamId = atoi(fields[1]);
        }
        bufferIndex = ptrPosition - buffer;
        isFileFinished = bufferIndex + 1 >= size;
    }
}

void CsvUtils::interpretGoalie(std::unordered_map<u32, Goaltender_t>& goalies,
                               const char* buffer,
                               size_t size)
{
    size_t bufferIndex = strchr(buffer, '\n') - buffer;

    bool isFileFinished = false;
    while (!isFileFinished) {
        char line[512] = {};

        const char* ptrPosition = strchr(buffer + bufferIndex, '\n') + 1;
        const char* ptrEndl = strchr(ptrPosition, '\n');
        if (!ptrEndl) {
            return;
        }
        std::memcpy(&line, ptrPosition, ptrEndl - ptrPosition + 1);
        line[511] = '\0';

        char* fields[15] = {};
        if (infoLine(line, fields)) {
            deserializeGoalie(goalies[std::atoi(fields[0])], fields);
        }
        bufferIndex = ptrPosition - buffer;
        isFileFinished = bufferIndex + 1 >= size;
    }
}
