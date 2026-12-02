"""Prepare the device's stock-referenced page and a standalone fallback page."""
from pathlib import Path
from xml.etree import ElementTree as ET
from stock_fx_off import compose, literal

# Our independently drawn fallback uses primitive shapes and the Field's stroke font.
# This card only appears if the unit cannot supply the verified stock artwork.
FALLBACK = b'''<g id="fxOff" display="none">
<rect x="0" y="0" width="480" height="220" fill="#000000" fill-opacity="0.8"/>
<rect x="108" y="75" width="264" height="70" rx="12" fill="#CDD0C2"/>
<rect x="179" y="80" width="188" height="60" rx="7" fill="#000000"/>
<rect x="113" y="80" width="60" height="60" rx="7" fill="#562F49"/>
<circle cx="143" cy="110" r="25" fill="#CDD0C2"/>
<rect x="129" y="100" width="28" height="20" fill="none" stroke="#562F49" stroke-width="2"/>
<path d="M 134 116 V 105 H 142 M 134 110 H 141 M 145 105 L 153 115 M 153 105 L 145 115" fill="none" stroke="#562F49" stroke-width="2"/>
<g id="fxOffText"><path d="M 273 117.5 V 102.5" fill="none" stroke="#CDD0C2" stroke-width="1.3"/></g>
</g>'''

def old_art(data):
    marker, size, opcode, text = data.split(b'\n', 3)
    assert marker == b'op1f picture 2' and text.endswith(b'\n')
    svg = text[:-1]
    assert size == b'size %d' % len(svg) and opcode == b'a %d' % len(svg)
    # The old authored plaque was the final top-level group in each device.
    tree = ET.fromstring(svg)
    assert tree[-1].get('id') == 'fxOff'
    cut = svg.index(b'<g id="fxOff"')
    assert svg.count(b'<g id="fxOff"') == 1
    scene = svg[:cut] + b'</svg>'
    assert len(ET.fromstring(scene)) == len(tree)-1
    return scene

def prepare(folder, primary, legacy):
    basefile = folder / (legacy+'.make')
    scene = old_art(basefile.read_bytes())
    scene = scene[:-6] + b'<g id="m94Cue0" display="none"><g transform="translate(0 11)"><g id="m94G00" display="none"><path d="M 1 3 H 5 C 7 3 8 8 11 8" fill="none" stroke="#7caacb" stroke-width="1.35"/></g><g id="m94G01" display="none"><path d="M 1 3 H 6 L 7 8 H 11" fill="none" stroke="#7caacb" stroke-width="1.35"/></g></g></g><g id="m94Cue1" display="none"><g transform="translate(0 157)"><g id="m94G10" display="none"><path d="M 1 8 C 4 8 4 2 7 2 S 9 8 11 8" fill="none" stroke="#b28859" stroke-width="1.35"/></g><g id="m94G11" display="none"><path d="M 1 8 V 4 C 1 1 11 1 11 4 V 8 Z" fill="none" stroke="#b28859" stroke-width="1.35"/></g></g></g><g id="m94Cue2" display="none"><g transform="translate(0 11)"><g id="m94G20" display="none"><path d="M 1 8 L 3 3 H 9 L 11 8" fill="none" stroke="#cdd0c2" stroke-width="1.35"/></g><g id="m94G21" display="none"><path d="M 1 8 L 4 3 L 6 8 L 8 3 L 11 8" fill="none" stroke="#cdd0c2" stroke-width="1.35"/></g></g></g><g id="m94Cue3" display="none"><g transform="translate(0 157)"><g id="m94G30" display="none"><path d="M 1 2 L 6 6 H 11 M 1 10 L 6 6" fill="none" stroke="#de5b46" stroke-width="1.35"/></g><g id="m94G31" display="none"><path d="M 1 9 L 6 2 L 11 9 Z" fill="none" stroke="#de5b46" stroke-width="1.35"/></g></g></g>' + b"</svg>"
    fallback = scene[:-6] + FALLBACK + b'</svg>'
    (folder / (primary+'.make')).write_bytes(compose(scene))
    basefile.write_bytes(literal(fallback))
    return scene, fallback
