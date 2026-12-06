"""Terminal accounting for owned ordinary Windows test drivers.

A route decision, capture acknowledgement, close observation and process exit
are different boundaries. No input is generated and no route outcome is changed.
"""
import importlib.util
import json
from pathlib import Path
import sys


def checker():
    previous = sys.path[:]
    try:
        sys.path.insert(0, str(Path(__file__).resolve().parent))
        spec = importlib.util.spec_from_file_location("ordinary_window_checker", Path(__file__).with_name("check-ordinary-save-reload.py"))
        result = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(result)
        return result
    finally:
        sys.path[:] = previous


def observe(path):
    """Read completed input observations while the child may still be running.

    An incomplete writer line is left unobserved; the final validator requires
    the complete original log, and never removes that line from the evidence.
    """
    result = []
    for line in Path(path).read_bytes().splitlines(keepends=True):
        if not line.endswith(b"\n"):
            break
        if line.startswith(b"NATIVE_INPUT "):
            row = json.loads(line.split(b" ", 1)[1])
            if type(row.get("tick")) is not int or row["tick"] != len(result) + 1:
                raise ValueError("noncontinuous ordinary observations")
            result.append(row)
    return result


def capture_observations(path, token):
    """Return complete actual observations only after this capture's next tick.

    A JSON/image acknowledgement precedes the host's next NATIVE_INPUT write.
    Drivers poll this while their owned child is alive, before posting WM_CLOSE.
    None means not yet observed; no tick or neutral sample is synthesized.
    """
    rows, captured, after = [], False, False
    for line in Path(path).read_bytes().splitlines(keepends=True):
        if not line.endswith(b"\n"):
            break
        if line.startswith(b"NATIVE_WINDOW_CAPTURE "):
            record = json.loads(line.split(b" ", 1)[1])
            if record.get("token") == token:
                if captured or record.get("status") != "captured" or not rows:
                    raise ValueError("invalid/duplicate live capture observation")
                captured = True
        elif line.startswith(b"NATIVE_INPUT "):
            row = json.loads(line.split(b" ", 1)[1])
            if type(row.get("tick")) is not int or row["tick"] != len(rows)+1:
                raise ValueError("noncontinuous ordinary observations")
            rows.append(row)
            if captured:
                after = True
    return rows if after else None


def validate(process, terminal, rows, directory):
    c = checker()
    require = c.require
    require(not process.get("lifecycle_error"), "driver failed lifecycle finalization")
    lifecycle = process.get("ordinary_window_lifecycle")
    require(isinstance(lifecycle, dict) and type(lifecycle.get("schema")) is int and lifecycle["schema"] == 1, "missing ordinary lifecycle receipt")
    route, close = lifecycle.get("route_tick"), lifecycle.get("close_observed_tick")
    require(all(type(n) is int for n in (route, close, process.get("trace_rows"), terminal.get("ticks"), lifecycle.get("terminal_ticks"))) and 0 < route <= close <= len(rows), "invalid route/capture/close bounds")
    require(process.get("trace_rows") == len(rows) == terminal.get("ticks") == lifecycle.get("terminal_ticks"), "final observed/terminal tick mismatch")
    require(process.get("route_trace_rows") == route and process.get("route_outcome", {}).get("last_tick") == route and
            lifecycle.get("route_status") == process["route_outcome"].get("status"), "route outcome or decision tick changed")
    require(process.get("normal_close_posted") is True and process.get("close_reason") == "route-owned-WM_CLOSE" and
            type(process.get("returncode")) is int and process["returncode"] == 0 and
            not process.get("forced_cleanup") and not process.get("watchdog_close"), "not a normal owned process exit")
    require(terminal.get("window_error") == 4 and terminal.get("frontier") == "00000000" and
            all(type(terminal.get(k)) is int and terminal[k] == 0 for k in
                ("host_phase", "host_error", "subsystem_error", "renderer_error", "world_gpu_error", "effect_post_error", "exit_code")), "ordinary terminal has a failure")
    require(rows[-1]["frontier"] == terminal["frontier"] and rows[-1]["scene_presents"] == terminal["scene_frames_presented"], "last actual observation differs from terminal")
    c.check_owned_events(dict(process=process, rows=rows[:close]), close)
    # Reuse existing neutral-tail checks, explicitly at the route boundary.
    proxy = dict(process, trace_rows=route)
    tail = c.check_neutral_capture_tail(dict(process=proxy, rows=rows), route)
    for row in rows[route-1:]:
        pad = row["input"]
        require(pad.get("digital") == 0 and pad.get("wire") == [128]*4 and
                all(pad.get(k) == 0 for k in ("held", "pressed", "released")) and pad.get("axes") == [0]*4,
                "route/capture/close tail is not neutral physical input")
    capture = None
    capture_dir = process.get("environment_overrides", {}).get("GODHAND_WINDOW_CAPTURE_DIR")
    if capture_dir:
        capture = c.check_backbuffer_capture(dict(process=proxy, rows=rows,
            fact=dict(path=str(Path(directory)/"process.json"))), Path(capture_dir), c.proof.Inputs())
        require(capture["observation_ticks"][1] <= close, "close lacks post-capture observation")
    else:
        require(not process.get("backbuffer_capture"), "capture lacks process environment binding")
    return dict(schema=1, route_tick=route, close_observed_tick=close, terminal_ticks=len(rows),
                route_status=lifecycle["route_status"], post_route_ticks=len(rows)-route,
                post_close_ticks=len(rows)-close, capture=capture,
                scope="all actual input observations retained; route result unchanged; owned close separately verified")


def finalize(process, directory, route_tick, close_tick):
    """Call only after the owned child has exited; retain every final log row."""
    directory = Path(directory)
    c = checker()
    rows = c.trace_rows(directory/"stderr.log")
    terminal = json.loads((directory/"stdout.log").read_bytes())
    process.update(route_trace_rows=route_tick, trace_rows=len(rows))
    process["ordinary_window_lifecycle"] = dict(schema=1, route_tick=route_tick,
        close_observed_tick=close_tick, terminal_ticks=len(rows), route_status=process["route_outcome"]["status"])
    # Store only boundaries; image/trace evidence is revalidated on export.
    validate(process, terminal, rows, directory)
    return process
