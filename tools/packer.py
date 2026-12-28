#!/usr/bin/env python3
"""Put the built programs into web/index.html: one page that works from the disk, without a server.

  python3 tools/packer.py saorin-nx.nro lvnsx-nx.nro saorin-packer.html
"""
import base64, gzip, os, sys

if len(sys.argv) != 4:
    sys.exit(__doc__)
page = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "web", "index.html"), encoding="utf-8").read()
tags = ""
for name, path in zip(("saorin", "lvnsx"), sys.argv[1:3]):
    data = open(path, "rb").read()
    if data[16:20] != b"NRO0":
        sys.exit(path + " is not an NRO")
    tags += '<script type="text/plain" id="nro-%s">%s</script>\n' % (name, base64.b64encode(gzip.compress(data, 9, mtime=0)).decode())
assert page.count("<!--NRO-->") == 1
open(sys.argv[3], "w", encoding="utf-8").write(page.replace("<!--NRO-->", tags))
