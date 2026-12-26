==== chunk 1
static int __ravifunc_1(lua_State *L) {
int raviX__error_code = 0;
int result = 0;
CallInfo *ci = L->ci;
LClosure *cl = clLvalue(ci->func);
TValue *k = cl->p->k;
StkId base = ci->u.l.base;
TValue ival0; settt_(&ival0, LUA_TNUMINT);
TValue fval0; settt_(&fval0, LUA_TNUMFLT);
TValue bval0; settt_(&bval0, LUA_TBOOLEAN);
TValue ival1; settt_(&ival1, LUA_TNUMINT);
TValue fval1; settt_(&fval1, LUA_TNUMFLT);
TValue bval1; settt_(&bval1, LUA_TBOOLEAN);
TValue ival2; settt_(&ival2, LUA_TNUMINT);
TValue fval2; settt_(&fval2, LUA_TNUMFLT);
TValue bval2; settt_(&bval2, LUA_TBOOLEAN);
TValue nilval; setnilvalue(&nilval);
L0:
// CLOSURE {Proc%2} {T(0)}
raviV_op_closure(L, ci, cl, 0, 0);
base = ci->u.l.base;
// STOREGLOBAL {T(0)} {Upval(_ENV), 'doit' Ks(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *src = R(0);
 raviV_settable_sskey(L, tab, key, src);
 base = ci->u.l.base;
}
// RET {L1}
{
luaF_close(L, base, LUA_OK);
base = ci->u.l.base;
}
{
 TValue *stackbase = ci->func;
 int wanted = ci->nresults;
 result = wanted == -1 ? 0 : 1;
 int available = 0;
 if (wanted == -1) wanted = available;
 int j = 0;
 while (j < wanted) {
  setnilvalue(S(j));
  j++;
 }
 L->top = S(0) + wanted;
 L->ci = ci->previous;
}
goto L1;
L1:
 return result;
Lbounds_error:
 raviX__error_code = 13;
Lraise_error:
 raviV_raise_error(L, raviX__error_code); /* does not return */
 return result;
}
static int __ravifunc_2(lua_State *L) {
int raviX__error_code = 0;
int result = 0;
CallInfo *ci = L->ci;
LClosure *cl = clLvalue(ci->func);
TValue *k = cl->p->k;
StkId base = ci->u.l.base;
lua_Integer raviX__i_0 = 0;
TValue ival0; settt_(&ival0, LUA_TNUMINT);
TValue fval0; settt_(&fval0, LUA_TNUMFLT);
TValue bval0; settt_(&bval0, LUA_TBOOLEAN);
TValue ival1; settt_(&ival1, LUA_TNUMINT);
TValue fval1; settt_(&fval1, LUA_TNUMFLT);
TValue bval1; settt_(&bval1, LUA_TBOOLEAN);
TValue ival2; settt_(&ival2, LUA_TNUMINT);
TValue fval2; settt_(&fval2, LUA_TNUMFLT);
TValue bval2; settt_(&bval2, LUA_TBOOLEAN);
TValue nilval; setnilvalue(&nilval);
L0:
// MOVi {-1 Kint(0)} {Tint(0)}
raviX__i_0 = -1LL;
// BR {L2}
goto L2;
L1:
 return result;
Lbounds_error:
 raviX__error_code = 13;
Lraise_error:
 raviV_raise_error(L, raviX__error_code); /* does not return */
 return result;
L2:
// EQ {local(what, 1), '&' Ks(0)} {T(0)}
{
 int result = 0;
 TValue *rb = R(1);
 TValue *rc = K(0);
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(2), result != 0);
}
// CBR {T(0)} {L7, L3}
{
const TValue *src_reg = R(2);
if (!l_isfalse(src_reg)) goto L7;
else goto L3;
}
L3:
// EQ {local(what, 1), '|' Ks(1)} {T(0)}
{
 int result = 0;
 TValue *rb = R(1);
 TValue *rc = K(1);
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(2), result != 0);
}
// CBR {T(0)} {L8, L4}
{
const TValue *src_reg = R(2);
if (!l_isfalse(src_reg)) goto L8;
else goto L4;
}
L4:
// EQ {local(what, 1), '<<' Ks(2)} {T(0)}
{
 int result = 0;
 TValue *rb = R(1);
 TValue *rc = K(2);
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(2), result != 0);
}
// CBR {T(0)} {L9, L5}
{
const TValue *src_reg = R(2);
if (!l_isfalse(src_reg)) goto L9;
else goto L5;
}
L5:
// EQ {local(what, 1), '>>' Ks(3)} {T(0)}
{
 int result = 0;
 TValue *rb = R(1);
 TValue *rc = K(3);
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(2), result != 0);
}
// CBR {T(0)} {L10, L6}
{
const TValue *src_reg = R(2);
if (!l_isfalse(src_reg)) goto L10;
else goto L6;
}
L6:
// EQ {local(what, 1), '~' Ks(4)} {T(0)}
{
 int result = 0;
 TValue *rb = R(1);
 TValue *rc = K(4);
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(2), result != 0);
}
// CBR {T(0)} {L11, L12}
{
const TValue *src_reg = R(2);
if (!l_isfalse(src_reg)) goto L11;
else goto L12;
}
L7:
// BAND {local(a, 0), Tint(0)} {T(0)}
{
 TValue *ra = R(2);
 TValue *rb = R(0);
 TValue *rc = &ival2; ival2.value_.i = raviX__i_0;
 luaO_arith(L, 7, rb, rc, ra);
base = ci->u.l.base;
}
// RET {T(0)} {L1}
{
 TValue *stackbase = ci->func;
 int wanted = ci->nresults;
 result = wanted == -1 ? 0 : 1;
 int available = 1;
 if (wanted == -1) wanted = available;
 int j = 0;
 if (0 < available) {
{
 const TValue *src_reg = R(2);
 TValue *dst_reg = S(0);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
 }
 j++;
 while (j < wanted) {
  setnilvalue(S(j));
  j++;
 }
 L->top = S(0) + wanted;
 L->ci = ci->previous;
}
goto L1;
L8:
// BOR {local(a, 0), Tint(0)} {T(0)}
{
 TValue *ra = R(2);
 TValue *rb = R(0);
 TValue *rc = &ival2; ival2.value_.i = raviX__i_0;
 luaO_arith(L, 8, rb, rc, ra);
base = ci->u.l.base;
}
// RET {T(0)} {L1}
{
 TValue *stackbase = ci->func;
 int wanted = ci->nresults;
 result = wanted == -1 ? 0 : 1;
 int available = 1;
 if (wanted == -1) wanted = available;
 int j = 0;
 if (0 < available) {
{
 const TValue *src_reg = R(2);
 TValue *dst_reg = S(0);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
 }
 j++;
 while (j < wanted) {
  setnilvalue(S(j));
  j++;
 }
 L->top = S(0) + wanted;
 L->ci = ci->previous;
}
goto L1;
L9:
// SHL {local(a, 0), 1 Kint(1)} {T(0)}
{
 TValue *ra = R(2);
 TValue *rb = R(0);
 TValue *rc = &ival2; ival2.value_.i = 1LL;
 luaO_arith(L, 10, rb, rc, ra);
base = ci->u.l.base;
}
// RET {T(0)} {L1}
{
 TValue *stackbase = ci->func;
 int wanted = ci->nresults;
 result = wanted == -1 ? 0 : 1;
 int available = 1;
 if (wanted == -1) wanted = available;
 int j = 0;
 if (0 < available) {
{
 const TValue *src_reg = R(2);
 TValue *dst_reg = S(0);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
 }
 j++;
 while (j < wanted) {
  setnilvalue(S(j));
  j++;
 }
 L->top = S(0) + wanted;
 L->ci = ci->previous;
}
goto L1;
L10:
// SHR {local(a, 0), 1 Kint(1)} {T(0)}
{
 TValue *ra = R(2);
 TValue *rb = R(0);
 TValue *rc = &ival2; ival2.value_.i = 1LL;
 luaO_arith(L, 11, rb, rc, ra);
base = ci->u.l.base;
}
// RET {T(0)} {L1}
{
 TValue *stackbase = ci->func;
 int wanted = ci->nresults;
 result = wanted == -1 ? 0 : 1;
 int available = 1;
 if (wanted == -1) wanted = available;
 int j = 0;
 if (0 < available) {
{
 const TValue *src_reg = R(2);
 TValue *dst_reg = S(0);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
 }
 j++;
 while (j < wanted) {
  setnilvalue(S(j));
  j++;
 }
 L->top = S(0) + wanted;
 L->ci = ci->previous;
}
goto L1;
L11:
// BNOT {local(a, 0)} {T(0)}
{
 TValue *ra = R(2);
 TValue *rb = R(0);
 raviV_op_bnot(L, ra, rb);
base = ci->u.l.base;
}
// RET {T(0)} {L1}
{
 TValue *stackbase = ci->func;
 int wanted = ci->nresults;
 result = wanted == -1 ? 0 : 1;
 int available = 1;
 if (wanted == -1) wanted = available;
 int j = 0;
 if (0 < available) {
{
 const TValue *src_reg = R(2);
 TValue *dst_reg = S(0);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
 }
 j++;
 while (j < wanted) {
  setnilvalue(S(j));
  j++;
 }
 L->top = S(0) + wanted;
 L->ci = ci->previous;
}
goto L1;
L12:
// RET {0 Kint(2)} {L1}
{
 TValue *stackbase = ci->func;
 int wanted = ci->nresults;
 result = wanted == -1 ? 0 : 1;
 int available = 1;
 if (wanted == -1) wanted = available;
 int j = 0;
 if (0 < available) {
{
 TValue *dst_reg = S(0);
 setivalue(dst_reg, 0LL);
}
 }
 j++;
 while (j < wanted) {
  setnilvalue(S(j));
  j++;
 }
 L->top = S(0) + wanted;
 L->ci = ci->previous;
}
goto L1;
}
EXPORT LClosure *mymain(lua_State *L) {
 LClosure *cl = luaF_newLclosure(L, 1);
 setclLvalue(L, L->top, cl);
 luaD_inctop(L);
 cl->p = luaF_newproto(L);
 Proto *f = cl->p;
 f->ravi_jit.jit_function = __ravifunc_1;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 0;
 f->is_vararg = 0;
 f->maxstacksize = 1;
 f->k = luaM_newvector(L, 1, TValue);
 f->sizek = 1;
 for (int i = 0; i < 1; i++)
  setnilvalue(&f->k[i]);
 {
  TValue *o = &f->k[0];
  setsvalue2n(L, o, luaS_newlstr(L, "doit", 4));
 }
 f->upvalues = luaM_newvector(L, 1, Upvaldesc);
 f->sizeupvalues = 1;
 f->upvalues[0].instack = 1;
 f->upvalues[0].idx = 0;
 f->upvalues[0].name = NULL; // _ENV
 f->upvalues[0].usertype = NULL;
 f->upvalues[0].ravi_type = 128;
 f->p = luaM_newvector(L, 1, Proto *);
 f->sizep = 1;
 for (int i = 0; i < 1; i++)
   f->p[i] = NULL;
 f->p[0] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[0];
 f->ravi_jit.jit_function = __ravifunc_2;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 2;
 f->is_vararg = 0;
 f->maxstacksize = 3;
 f->k = luaM_newvector(L, 5, TValue);
 f->sizek = 5;
 for (int i = 0; i < 5; i++)
  setnilvalue(&f->k[i]);
 {
  TValue *o = &f->k[2];
  setsvalue2n(L, o, luaS_newlstr(L, "<<", 2));
 }
 {
  TValue *o = &f->k[0];
  setsvalue2n(L, o, luaS_newlstr(L, "&", 1));
 }
 {
  TValue *o = &f->k[3];
  setsvalue2n(L, o, luaS_newlstr(L, ">>", 2));
 }
 {
  TValue *o = &f->k[1];
  setsvalue2n(L, o, luaS_newlstr(L, "|", 1));
 }
 {
  TValue *o = &f->k[4];
  setsvalue2n(L, o, luaS_newlstr(L, "~", 1));
 }
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 return cl;
}
==== 1 chunks compiled
