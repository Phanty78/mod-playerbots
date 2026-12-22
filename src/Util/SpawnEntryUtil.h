/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_SPAWNENTRYUTIL_H
#define PLAYERBOTS_SPAWNENTRYUTIL_H

#include "CreatureData.h"
#include "ObjectMgr.h"
#include "SpawnData.h"
#include <vector>

namespace PlayerbotSpawn
{
inline void AppendEntries(CreatureData const& data, std::vector<uint32>& entries)
{
    // A spawn group entry list replaces the spawn's own entry list.
    SpawnGroupRollData const* roll = sObjectMgr->GetSpawnGroupRollData(data.spawnGroupId, SPAWN_TYPE_CREATURE);
    if (roll && !roll->entries.empty())
    {
        for (SpawnGroupEntryLimit const& limit : roll->entries)
            entries.push_back(limit.entry);

        return;
    }

    if (SpawnEntryList const* spawnEntries = sObjectMgr->GetSpawnEntries(SPAWN_TYPE_CREATURE, data.spawnId))
    {
        for (SpawnEntryChoice const& choice : *spawnEntries)
            entries.push_back(choice.entry);

        return;
    }

    entries.push_back(data.id);
}

inline bool HasEntry(CreatureData const& data, uint32 entry)
{
    SpawnGroupRollData const* roll = sObjectMgr->GetSpawnGroupRollData(data.spawnGroupId, SPAWN_TYPE_CREATURE);
    if (roll && !roll->entries.empty())
    {
        for (SpawnGroupEntryLimit const& limit : roll->entries)
            if (limit.entry == entry)
                return true;

        return false;
    }

    if (SpawnEntryList const* spawnEntries = sObjectMgr->GetSpawnEntries(SPAWN_TYPE_CREATURE, data.spawnId))
    {
        for (SpawnEntryChoice const& choice : *spawnEntries)
            if (choice.entry == entry)
                return true;

        return false;
    }

    return data.id == entry;
}
}

#endif
