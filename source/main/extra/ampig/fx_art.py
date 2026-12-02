"""Prepare the device's stock-referenced page and a standalone fallback page."""
from stock_fx_off import compose, literal

# Our independently drawn fallback uses primitive shapes and the Field's stroke font.
# This card only appears if the unit cannot supply the verified stock artwork.
FALLBACK = b'''<g id="fxOff">
<rect x="0" y="0" width="480" height="220" fill="#000000" fill-opacity="0.8"/>
<rect x="108" y="75" width="264" height="70" rx="12" fill="#CDD0C2"/>
<rect x="179" y="80" width="188" height="60" rx="7" fill="#000000"/>
<rect x="113" y="80" width="60" height="60" rx="7" fill="#562F49"/>
<circle cx="143" cy="110" r="25" fill="#CDD0C2"/>
<rect x="129" y="100" width="28" height="20" fill="none" stroke="#562F49" stroke-width="2"/>
<path d="M 134 116 V 105 H 142 M 134 110 H 141 M 145 105 L 153 115 M 153 105 L 145 115" fill="none" stroke="#562F49" stroke-width="2"/>
<g id="fxOffText"><path d="M 273 117.5 V 102.5" fill="none" stroke="#CDD0C2" stroke-width="1.3"/></g>
</g>'''

def prepare(folder, primary, legacy, scene):
    scene = scene[:-6] + b'<g id="m94Cue0" display="none"><g transform="translate(0 11)"><g id="m94G00" display="none"><path d="M 1 9 V 5 C 1 1 11 1 11 5 V 9 H 1" fill="none" stroke="#7caacb" stroke-width="1.35"/></g><g id="m94G01" display="none"><path d="M 1 5 H 3 L 8 2 V 8 L 3 5 M 8 2 V 8 M 8 5 H 11" fill="none" stroke="#7caacb" stroke-width="1.35"/></g><g id="m94G02" display="none"><path d="M 1 3 H 5 L 6 7 H 11 M 1 9 H 11" fill="none" stroke="#7caacb" stroke-width="1.35"/></g></g></g><g id="m94Cue1" display="none"><g transform="translate(0 157)"><g id="m94G10" display="none"><path d="M 1 4 C 4 1 8 1 11 4 M 1 8 C 4 5 8 5 11 8" fill="none" stroke="#b28859" stroke-width="1.35"/></g><g id="m94G11" display="none"><path d="M 1 8 L 6 2 L 11 8 M 3 8 L 6 5 L 9 8" fill="none" stroke="#b28859" stroke-width="1.35"/></g><g id="m94G12" display="none"><path d="M 1 2 C 6 2 6 8 11 8" fill="none" stroke="#b28859" stroke-width="1.35"/></g></g></g>' + b"</svg>"
    fallback = scene[:-6] + FALLBACK + b'</svg>'
    (folder / (primary+'.make')).write_bytes(compose(scene))
    (folder / (legacy+'.make')).write_bytes(literal(fallback))
    return scene, fallback
