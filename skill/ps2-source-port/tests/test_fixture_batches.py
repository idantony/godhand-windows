from pathlib import Path
import runpy
import unittest

helpers = runpy.run_path(str(Path(__file__).resolve().parents[1] / "scripts/fixture-batches.py"))
render = helpers["render"]
signature = helpers["link_signature"]

SOURCE = '''#include "../../src/impl.c"
#include <stdint.h>
#define C(x) ((x) ? 1 : 0)
static int ready(void) { return state.ready; }
int main(int argc, char **argv) { return C(ready() && argc == 3); }
'''


def case(name, source=SOURCE, flags=("cc", "-O2")):
    return name, f"tests/platform/{name}.c", source, flags


class FixtureBatches(unittest.TestCase):
    def test_shared_implementation_and_local_symbols(self):
        body = render([case("a"), case("b")], functions=("ready",))
        self.assertEqual(body.count('#include "../../src/impl.c"'), 1)
        self.assertEqual(body.count("#undef C"), 2)
        self.assertEqual(body.count("#undef main"), 2)
        self.assertIn("#define ready(...) fixture_1_ready(__VA_ARGS__)", body)
        self.assertIn("state.ready", body)
        self.assertIn('if (!strcmp(key, "b")) return fixture_1_main(argc - 1, argv + 1);', body)
        self.assertIn("argv[1] = argv[0];", body)
        self.assertIn('#line 3 "tests/platform/a.c"', body)

    def test_unreviewed_cases(self):
        for bad in (case("a"), case("../b"), case("b", flags=("cc", "-O0")),
                    case("b", SOURCE.replace("impl.c", "other.c")),
                    case("b", SOURCE.replace("int main", "int other")),
                    case("b", SOURCE + "#pragma pack(1)\n"),
                    case("b", SOURCE + '#include "other.h"\n'),
                    case("b", SOURCE.replace("state.ready;", "state.ready();"))):
            with self.subTest(bad=bad[0]), self.assertRaises(ValueError):
                render([case("a"), bad], functions=("ready",))
        with self.assertRaises(ValueError):
            render([case("a"), case("b")], names=("ready",))

    def test_transport_and_order_are_part_of_identity(self):
        def link(name, *extra):
            return signature(["cc", name + ".o", *extra, "lib.a", "-o", name + ".exe"],
                             name + ".o", name + ".exe")
        self.assertEqual(link("a"), link("b"))
        self.assertNotEqual(link("a"), link("b", "recorder.o"))
        self.assertNotEqual(link("a", "x.o", "y.o"), link("a", "y.o", "x.o"))
        for arg in ("@link.rsp", "a.o", "-o", "a.exe"):
            with self.assertRaises(ValueError):
                link("a", arg)


if __name__ == "__main__":
    unittest.main()
