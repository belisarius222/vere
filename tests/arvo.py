"""Exercise the mature kernel from an Urbit checkout using Vere's evaluator.

Run with python3 tests/arvo.py path/to/urbit-binary path/to/urbit-repo
Build Vere with -Dcopt=-DU3_ARVO_TEST to check native results against Nock.
"""

import argparse
import subprocess
from pathlib import Path


def atom(data):
    """A little-endian Hoon @ux literal, grouped from the right."""
    digits = data[::-1].hex().lstrip("0") or "0"
    first = len(digits) % 4 or 4
    return "0x" + digits[:first] + "".join(
        "." + digits[i:i + 4] for i in range(first, len(digits), 4)
    )


# Give +load a minimal pair of versioned libraries and no installed vanes.
# The queries cover a miss, an invalid path and three ways to read lac.fad.
CHECK = b"""
=/  lib  !>  |%  ++  lull  %1  ++  zuse  %1  --
=/  kel=wynn  ~[hoon/135 arvo/234 lull/1 zuse/1]
=/  ker  ..poke(lul.mod lib, zus.mod lib, kel.ver.zen kel, lac.fad &)
=/  tim  ~2026.1.1
=/  res  (poke:ker tim //arvo %verb ~)
=/  on  (poke:ker tim //arvo %verb ~ &)
=/  off  (poke:ker tim //arvo %verb ~ |)
=/  seed  (shaz 42)
=/  init  ker(eny seed)
=/  wax  (poke:init tim //arvo %wack seed)
=/  zer  (poke:init tim //arvo %wack 0)
=/  mix  (shaz (cat 3 seed tim))
=/  lod  (load:ker %234 *debt +13:ker)
=/  nul  (peek:ker ~ %& ~)
=/  mis  (peek:ker ~ %| %once %x %base ~)
=/  hit  (peek:ker ~ %| %once %$ %$ %fad %lac ~)
::  Same ship/time, different query. Then vary each part of the memo key.
=/  lag  (peek:ker ~ %| %once %$ %$ %zen %lag ~)
=/  later  ker(now tim)
=/  timed  (peek:later ~ %| %once %$ %$ %fad %lac ~)
=/  other  later(our ~bus)
=/  moved  (peek:other ~ %| %once %$ %$ %fad %lac ~)
=/  bem=beam  [[our.ker %$ %da now.ker] /fad/lac]
=/  direct  (peek:ker ~ %| %beam %$ bem)
=/  path-hit  (peek:ker ~ %& (en-omen [%$ bem]))
=/  val  (wish:ker 'zuse')
=/  ent  (shaz (cat 3 eny.ker tim))
?>  ?&  =(val 1)
        =(~ nul)
        =(~ mis)
        ?=([~ %omen *] hit)
        =(`[%omen (en-omen [%$ [[our.ker %$ %da now.ker] /zen/lag]]) %noun lag.zen.ker] lag)
        =(`[%omen (en-omen [%$ [[our.ker %$ %da tim] /fad/lac]]) %noun &] timed)
        =(`[%omen (en-omen [%$ [[~bus %$ %da tim] /fad/lac]]) %noun &] moved)
        =(`[%noun &] direct)
        =(direct path-hit)
        =([~ ker(now tim, eny ent, lac.fad |)] res)
        =([~ ker(now tim, eny ent)] on)
        =(res off)
        =([~ init(now tim, eny (shaz (cat 3 mix seed)))] wax)
        =([~ init(now tim, eny (shaz mix))] zer)
        ?=(^ -.lod)
    ==
%arvo-ok
"""


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("vere")
    parser.add_argument("urbit", type=Path)
    args = parser.parse_args()
    sys = args.urbit / "pkg/arvo/sys"
    hoon = (sys / "hoon.hoon").read_bytes()
    arvo = (sys / "arvo.hoon").read_bytes()

    # Follow +boot. Recompile Hoon with itself so !> uses this revision's
    # type representation even if the embedded ivory pill is older.
    # The larval core's +15 is the mature kernel captured by +molt.
    program = f"""=>
{hoon.decode()}
=/  old  .
=/  hun  {atom(hoon)}
=/  arv  {atom(arvo)}
=/  chk  {atom(CHECK)}
=/  hot  (slum old [%noun hun])
=/  cop  .*(0 +.hot)
=/  hyp  -:(slum cop [-.hot '+>'])
=/  rav  (slum cop [hyp arv])
=/  voc  .*(+>.cop [%7 +.rav %0 7])
=/  typ  -:(slum cop [-.rav '+>'])
=/  mat  -:(slum cop [typ '+15'])
=/  fol  +:(slum cop [mat chk])
?>  =(%arvo-ok .*(+15:voc fol))
%arvo-ok
"""
    result = subprocess.run([args.vere, "eval"], input=program, text=True,
                            stdout=subprocess.PIPE)
    print(result.stdout)
    if result.returncode or "%arvo-ok" not in result.stdout:
        raise SystemExit("Arvo kernel check failed")


if __name__ == "__main__":
    main()
