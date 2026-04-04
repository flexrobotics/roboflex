#include "roboflex_core/core.h"
#include "test_harness.h"

using namespace roboflex::core;

namespace {

class CountingNode : public Node {
public:
    using Node::Node;

    void receive(MessagePtr) override
    {
        received_count += 1;
    }

    int received_count = 0;
};

class InspectableNode : public Node {
public:
    using Node::Node;

    uint64_t send_count() const
    {
        return message_send_counter;
    }
};

class StableStringNode : public Node {
public:
    using Node::Node;

    std::string to_string() const override
    {
        return "<StableStringNode \"" + get_name() + "\">";
    }
};

} // namespace

ROBOFLEX_TEST(signal_nullptr_is_a_no_op)
{
    InspectableNode source("source");
    CountingNode sink("sink");

    source.connect(sink);

    ROBOFLEX_CHECK(source.signal(nullptr) == nullptr);
    ROBOFLEX_CHECK_EQ(source.send_count(), 0u);
    ROBOFLEX_CHECK_EQ(sink.received_count, 0);
}

ROBOFLEX_TEST(signal_self_nullptr_is_a_no_op)
{
    InspectableNode source("source");

    ROBOFLEX_CHECK(source.signal_self(nullptr) == nullptr);
    ROBOFLEX_CHECK_EQ(source.send_count(), 0u);
}

ROBOFLEX_TEST(graph_to_string_renders_depth_indentation)
{
    StableStringNode root("root");
    StableStringNode child1("child1");
    StableStringNode child2("child2");
    StableStringNode grandchild("grandchild");

    root.connect(child1);
    root.connect(child2);
    child1.connect(grandchild);

    const std::string expected =
        "<StableStringNode \"child1\">\n"
        "  <StableStringNode \"grandchild\">\n"
        "<StableStringNode \"child2\">\n";

    ROBOFLEX_CHECK_EQ(root.graph_to_string(), expected);
}

ROBOFLEX_TEST(graph_to_string_honors_initial_level)
{
    StableStringNode root("root");
    StableStringNode child("child");

    root.connect(child);

    const std::string expected =
        "      <StableStringNode \"child\">\n";

    ROBOFLEX_CHECK_EQ(root.graph_to_string(3), expected);
}
