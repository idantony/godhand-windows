import runpy
import unittest
from pathlib import Path


script = Path(__file__).resolve().parents[1] / "scripts" / "find-test-clients.py"
changed_symbols = runpy.run_path(str(script))["changed_symbols"]


class ChangedSymbols(unittest.TestCase):
    def test_internal_change_selects_outer_api_without_callees(self):
        diff = """diff --git a/src/core/actor.c b/src/core/actor.c
@@ -20 +21 @@ int gh_actor_hit(
-  return gh_old_reaction(p);
+  return gh_new_reaction(p);
@@ -81,0 +82 @@ int gh_actor_hit(
+  if (gh_unrelated_flag(p)) return 1;
"""
        self.assertEqual(changed_symbols(diff), {"gh_actor_hit"})

    def test_unrelated_header_context_and_callback_typedef(self):
        diff = """@@ -4,0 +5 @@ int gh_earlier(void);
+int gh_current(void);
@@ -14,0 +16 @@ typedef gh_scene_status (*gh_callback)(void *,uint32_t
+typedef gh_scene_status (*gh_callback)(void *, unsigned);
@@ -20 +22 @@ static int gh_previous(void){return 0;}
+/* Changed comment */
"""
        self.assertEqual(changed_symbols(diff), {"gh_current"})

    def test_signatures_headers_and_fragments(self):
        diff = """diff --git a/src/x.h b/src/x.h
@@ -1 +1 @@
-int gh_old(int);
+int gh_new(int);
+  if (gh_common_utility(x)) return 1;
diff --git a/src/core/task.inc b/src/core/task.inc
@@ -0,0 +1 @@
+static const char *gh_label(void)
+  return gh_noise();
"""
        self.assertEqual(changed_symbols(diff), {"gh_new", "gh_old", "gh_label"})
