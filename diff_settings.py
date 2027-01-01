"""Settings for asm-differ. Build with `ninja` first, then from the repo root:

    .venv/bin/python tools/asm-differ/diff.py func_80017C18
    .venv/bin/python tools/asm-differ/diff.py -mw func_80017C18   # rebuild and watch
"""


def apply(config, args):
    config["arch"] = "mipsel"
    config["baseimg"] = "SLPS_012.19"
    config["myimg"] = "build/main/SLPS_012.19"
    config["mapfile"] = "build/main/main.map"
    config["source_directories"] = ["src", "include"]
    config["objdump_executable"] = "mipsel-linux-gnu-objdump"
    config["make_command"] = ["ninja", "build/main/SLPS_012.19"]
