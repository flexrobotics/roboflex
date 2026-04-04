#include <filesystem>
#include <string>
#include <unistd.h>

#include "roboflex_core/core_messages/core_messages.h"
#include "roboflex_core/core_nodes/universal_data_player.h"
#include "roboflex_core/core_nodes/universal_data_saver.h"
#include "test_harness.h"

using namespace roboflex::core;
using namespace roboflex::nodes;

namespace {

class InspectableUniversalDataPlayer : public UniversalDataPlayer {
public:
    using UniversalDataPlayer::UniversalDataPlayer;

    unsigned int messages_replayed() const
    {
        return num_messages_replayed;
    }

    unsigned long int bytes_replayed() const
    {
        return num_bytes_replayed;
    }
};

std::filesystem::path make_test_path(const std::string& stem)
{
    auto path = std::filesystem::temp_directory_path() /
                (stem + "_" + std::to_string(::getpid()) + ".rflx");
    return path;
}

} // namespace

ROBOFLEX_TEST(universal_data_player_accounts_bytes_once)
{
    const auto path = make_test_path("roboflex_universal_data_player");
    const auto path_string = path.string();

    {
        UniversalDataSaver saver(path_string, false);
        auto first = std::make_shared<BlankMessage>("First");
        auto second = std::make_shared<StringMessage>("Second", "payload");
        const auto expected_bytes = first->get_raw_size() + second->get_raw_size();

        saver.record_message(first);
        saver.record_message(second);
        saver.flush();

        InspectableUniversalDataPlayer player(
            path_string,
            "TestPlayer",
            false,
            false,
            false,
            false);

        ROBOFLEX_CHECK(player.produce());
        ROBOFLEX_CHECK_EQ(player.bytes_replayed(), first->get_raw_size());
        ROBOFLEX_CHECK(player.produce());
        ROBOFLEX_CHECK_EQ(player.bytes_replayed(), expected_bytes);
        ROBOFLEX_CHECK(!player.produce());
        ROBOFLEX_CHECK_EQ(player.bytes_replayed(), expected_bytes);
    }

    std::filesystem::remove(path);
}
