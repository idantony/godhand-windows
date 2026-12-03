#include "../src/platform/startup_qa_capture_scenes.h"

#include <cassert>
#include <string>

int main()
{
    QACaptureScenes scenes;
    assert(!scenes.enabled && !scenes.due(1, 0));
    assert(scenes.parse("1,300,18446744073709551615"));
    assert(scenes.due(1, 0) && !scenes.due(2, 0) && scenes.missed(2, 0));
    assert(scenes.due(300, 1));
    assert(scenes.contains(300) && !scenes.contains(301));
    assert(!scenes.parse("2")); // Reject replacing an already configured plan.

    for (const char *text : {"", "0", "1,1", "2,1", "1,", "1,,2", "-1", "+1",
                             "1 2", "1,x", "18446744073709551616"}) {
        QACaptureScenes invalid;
        assert(!invalid.parse(text));
        assert(!invalid.enabled && invalid.scenes.empty());
    }

    std::string list;
    for (unsigned i = 1; i <= 120; ++i) {
        if (i > 1) list += ",";
        list += std::to_string(i);
    }
    QACaptureScenes maximum;
    assert(maximum.parse(list.c_str()) && maximum.scenes.size() == 120);

    QACaptureScenes too_many;
    list += ",121";
    assert(!too_many.parse(list.c_str()));
    assert(!too_many.enabled && too_many.scenes.empty());
}
