/// @file Mature Arvo entry points and +loop:le:part. The loop door is
/// [battery [[pit vil] soul] [run out gem dud but] part].
#include "noun.h"
#include "jets/q.h"
#include "jets/w.h"

// Consume the door and route a borrowed move. Keep Hoon's tracing and
// diagnostic paths for verbose events and malformed return ducts.
static u3_noun
_arvo_step(u3_noun cor, u3_noun mov, u3_noun gem)
{
  u3_noun duc, bal, tag, dat;
  u3x_trel(mov, &duc, &tag, &dat);

  if ( c3y == u3x_at(54, cor) ) {  // lac.fad
    if ( c3_s4('h','u','r','l') == tag ) {
      u3_noun err;
      u3x_trel(dat, &err, &tag, &dat);
      cor = u3i_edit(cor, 238, u3nc(u3_nul, u3k(err)));  // dud
    }

    switch ( tag ) {
      case c3__pass: {
        u3_noun wir, not;
        u3x_cell(dat, &wir, &not);
        bal = u3nc(u3nc(u3k(u3h(gem)), u3k(wir)), u3k(duc));
        return u3n_slam_on(u3j_hook(cor, "call"), u3nc(bal, u3k(not)));
      }
      case c3__slip:
        bal = u3nc(u3k(duc), u3k(dat));
        return u3n_slam_on(u3j_hook(cor, "call"), bal);

      case c3__give: {
        u3_noun wir, tel, way;
        if ( (c3y == u3r_cell(duc, &wir, &tel)) &&
             (c3y == u3r_cell(wir, &way, &wir)) ) {
          bal = u3nq(u3k(tel), u3k(wir), u3k(way), u3k(dat));
          return u3n_slam_on(u3j_hook(cor, "take"), bal);
        }
      } break;
    }
  }

  bal = u3k(mov);
  return u3n_slam_on(u3j_hook(cor, "step"), bal);
}

u3_noun
u3w_arvo_loop(u3_noun cor)
{
  u3_noun cur = u3k(cor);

  while ( 1 ) {
    u3_noun run, out, gem, dud, but;
    u3x_quil(u3x_at(14, cur), &run, &out, &gem, &dud, &but);

    // An upgrade transfers the remaining work and effects to the new
    // kernel. Only +abet knows how to construct that version's heir.
    if ( u3_nul != but ) {
      return u3j_hook(cur, "abet");
    }
    if ( u3_nul == run ) {
      u3_noun pro = u3nt(c3y, u3qb_flop(out), u3k(u3x_at(13, cur)));
      u3z(cur);
      return pro;
    }

    u3_noun pan, res, moz;
    u3x_cell(run, &pan, &res);
    u3x_cell(pan, &gem, &moz);
    if ( u3_nul == moz ) {
      cur = u3i_edit(cur, 28, u3k(res));
      continue;
    }

    // Pop before dispatch. A vane may prepend a new plan, change the
    // soul, emit effects, or request a reboot. Re-read all of it next turn.
    u3_noun mov, tel;
    u3x_cell(moz, &mov, &tel);
    u3_noun nex = u3nc(u3nc(u3k(gem), u3k(tel)), u3k(res));
    u3_noun sta = u3nq(nex, u3k(out), u3k(gem), u3nc(u3_nul, u3_nul));
    u3_noun dor = u3i_edit(u3k(cur), 14, sta);
    u3_noun pro = _arvo_step(dor, mov, gem);
    u3z(cur);
    cur = pro;
  }
}

// Each entry gate closes over [battery [arvo soul] hooks]. The hooks
// construct a fresh door and supply the version-specific Hoon operations.
static u3_noun
_arvo_apply(u3_noun ker, const c3_c* nam_c, u3_noun sam)
{
  return u3n_slam_on(u3j_hook(u3k(u3x_at(7, ker)), nam_c), sam);
}

// Consume the door and argument. A reboot returns a trap whose new kernel
// must be used verbatim, including its battery and captured environment.
static u3_noun
_arvo_run(u3_noun ker, u3_noun eng, const c3_c* nam_c, u3_noun arg)
{
  u3_noun dor = u3n_slam_on(u3j_hook(eng, nam_c), arg);
  u3_noun res = u3j_hook(dor, "loop");
  u3_noun pro;

  if ( c3y == u3h(res) ) {
    u3_noun out, sol;
    u3x_cell(u3t(res), &out, &sol);
    pro = u3nc(u3k(out), u3i_edit(u3k(ker), 13, u3k(sol)));
  }
  else {
    pro = u3n_kick_on(u3k(u3t(res)));
  }
  u3z(res);
  return pro;
}

u3_noun
u3w_arvo_load(u3_noun cor)
{
  u3_noun ker = u3x_at(u3x_con, cor);
  u3_noun hir = u3x_at(u3x_sam, cor);
  u3t_mean(c3__load);
  u3t_sstack_push(u3i_string("load/arvo"));
  u3_noun sol = _arvo_apply(ker, "restore", u3k(hir));
  u3_noun eng = _arvo_apply(ker, "engine", sol);
  u3_noun pro = _arvo_run(ker, eng, "jump", u3k(u3x_at(6, hir)));
  u3t_sstack_pop();
  u3t_drop();
  return pro;
}

u3_noun
u3w_arvo_poke(u3_noun cor)
{
  u3_noun ker = u3x_at(u3x_con, cor);
  u3_noun sol = u3x_at(13, ker);
  u3_noun now, ovo, who, old, eny;
  u3x_cell(u3x_at(u3x_sam, cor), &now, &ovo);
  u3x_trel(u3h(sol), &who, &old, &eny);

  u3t_sstack_push(u3i_string("poke/arvo"));
  u3_noun mix = u3qc_cat(3, u3x_atom(eny), u3x_atom(now));
  u3_noun ent = _arvo_apply(ker, "hash", mix);
  u3_noun nex = u3nc(u3nt(u3k(who), u3k(now), ent), u3k(u3t(sol)));
  u3t_mean(_arvo_apply(ker, "trace", u3k(u3x_at(6, ovo))));
  u3_noun eng = _arvo_apply(ker, "engine", nex);
  u3_noun pro = _arvo_run(ker, eng, "poke", u3k(ovo));
  u3t_drop();
  u3t_sstack_pop();
  return pro;
}

u3_noun
u3w_arvo_wish(u3_noun cor)
{
  u3_noun ker = u3x_at(u3x_con, cor);
  u3_noun sol = u3x_at(13, ker);
  u3_noun zus = u3x_at(126, sol);  // zus.mod
  u3t_sstack_push(u3i_string("wish/arvo"));
  u3_noun gen = _arvo_apply(ker, "parse", u3k(u3x_at(u3x_sam, cor)));
  u3_noun vaz = _arvo_apply(ker, "compile", u3nc(u3k(zus), gen));
  u3_noun pro = u3k(u3t(vaz));
  u3z(vaz);
  u3t_sstack_pop();
  return pro;
}

u3_noun
u3w_arvo_peek(u3_noun cor)
{
  u3_noun ker = u3x_at(u3x_con, cor);
  u3_noun sol = u3x_at(13, ker);
  u3_noun lyc, tag, nom, omn;
  c3_o    pat = c3n;
  u3x_trel(u3x_at(u3x_sam, cor), &lyc, &tag, &nom);

  u3t_sstack_push(u3i_string("peek/arvo"));
  if ( c3y == tag ) {
    u3_noun mon = _arvo_apply(ker, "decode", u3k(nom));
    if ( u3_nul == mon ) {
      u3t_sstack_pop();
      return u3_nul;
    }
    omn = u3k(u3t(mon));
    u3z(mon);
  }
  else if ( c3__beam == u3h(nom) ) {
    omn = u3k(u3t(nom));
  }
  else {
    u3_noun vis, syd, tyl;
    u3x_trel(u3t(nom), &vis, &syd, &tyl);
    u3_noun dat = u3nc(c3__da, u3k(u3x_at(10, sol)));
    u3_noun bek = u3nt(u3k(u3x_at(4, sol)), u3k(syd), dat);
    omn = u3nt(u3k(vis), bek, u3k(tyl));
    pat = c3y;
  }

  u3_noun eng = _arvo_apply(ker, "engine", u3k(sol));
  u3_noun sam = u3nt(u3k(lyc), u3_nul, u3k(omn));
  u3_noun res = u3n_slam_on(u3j_hook(eng, "peek"), sam);
  u3_noun pro = u3_nul;
  if ( (u3_nul != res) && (u3_nul != u3t(res)) ) {
    u3_noun met = u3t(u3t(res));
    u3_noun dat = u3nc(u3k(u3h(met)), u3k(u3x_at(7, met)));
    if ( c3y == pat ) {
      u3_noun pax = _arvo_apply(ker, "encode", u3k(omn));
      dat = u3nt(c3__omen, pax, dat);
    }
    pro = u3nc(u3_nul, dat);
  }
  u3t_sstack_pop();
  u3z(omn);
  u3z(res);
  return pro;
}
