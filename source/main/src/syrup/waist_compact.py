"""Bounds-based decimal compaction for authored Syrup waist paths.

Retains the same absolute path opcodes, number count, presentation attributes,
and 17 independently addressable display layers. No renderer extension needed.
"""
import re
from decimal import Decimal, ROUND_HALF_UP

WAIST_GROUP = re.compile(r'(<g id="syrupWaist(?:0[0-9]|1[0-6])"[^>]*>)(.*?)(</g>)', re.S)
D_ATTRIBUTE = re.compile(r' d="([^"]+)"')
NUMBER = re.compile(r'[+-]?(?:[0-9]+(?:\.[0-9]*)?|\.[0-9]+)')
TOKEN = re.compile(r'[MLCHVZ]|[+-]?(?:[0-9]+(?:\.[0-9]*)?|\.[0-9]+)')

def compact_waist_svg(svg, places=1):
    scale=Decimal(1).scaleb(-places)
    def path(match):
        d=match[1]
        if ''.join(TOKEN.findall(d)) != ''.join(d.split()).replace(',',''):
            raise ValueError('expected only absolute M/L/C/H/V/Z paths before waist compaction')
        def coord(num):
            val=Decimal(num[0]).quantize(scale,rounding=ROUND_HALF_UP)
            return format(val,'f').rstrip('0').rstrip('.') if val else '0'
        rounded=NUMBER.sub(coord,d)
        # A command letter is itself a token separator. Keep spaces between
        # numbers, including signed tokens, for the conservative Field grammar.
        rounded=re.sub(r'[ ,]+(?=[MLCHVZ])','',rounded)
        return ' d="'+rounded+'"'
    def group(match):
        if '<g' in match[2] or '<path' not in match[2]:
            raise ValueError('unexpected waist group shape')
        return match[1]+D_ATTRIBUTE.sub(path,match[2])+match[3]
    svg,count=WAIST_GROUP.subn(group,svg)
    if count!=17:
        raise ValueError(f'expected 17 waist groups, found {count}')
    return svg
