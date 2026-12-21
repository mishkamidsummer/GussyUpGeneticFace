/* Gamebryo/GZ interfaces in The Sims 2 Ultimate Collection (32-bit).
 * The SimAntics interaction is the only caller which requests a write. */
typedef unsigned char Byte;
typedef unsigned short Word;
typedef unsigned int Dword;
typedef __UINTPTR_TYPE__ Address;
#ifndef FACE_TEST
#define THIS __attribute__((thiscall))
#else
#define THIS
#endif
#define WIN __attribute__((stdcall))
#define NIL ((void *)0)
typedef struct Object { void **method; } Object;
typedef struct { Dword type, group, instance, high; } Key;
typedef struct { const Byte *begin, *end, *limit; } Span;
typedef struct { void *vtable; const char *begin, *end, *capacity; Dword extra; } GameString;
typedef struct { char stem[520]; unsigned size; } Owner;
typedef struct { Object *face, *segment; Key key; Owner owner; } Record;
typedef struct { Object *db; Record genetic, cosmetic; } Faces;
typedef struct {
    int ticket;
    Word nid;
    Dword group;
    Owner owner;
    Object *genetic, *cosmetic;
} Edit;

enum { FACE_TYPE = 0xcccef852u, FACE_IID = 0xaccef84cu, SEGMENT_IID = 0x656b8f0cu };
enum { FAILED = -1, MISSING_FACE = -2, CONFLICT = -3, UNVERIFIED = -4,
       SAME = 0, UPDATED = 1, ALREADY = 2 };
enum { BEGIN = 1, FINISH = 2, ADOPT = 3, ABANDON = 4 };
static Edit active;
static int serial;
#ifndef FACE_TEST
static Byte *module;
#define GAME(va) (module + ((va) - 0x00400000u))
#else
static void *test_engine(unsigned va);
#define GAME(va) test_engine(va)
#endif

#define METHOD(ret, signature, o, slot) ((ret (THIS *) signature)((o)->method[(slot) / 4]))
#define GLOBAL_OBJECT(va) (((Object *(*)(void))GAME(va))())
static Object *borrow(Object *o, unsigned slot) {
    return o ? METHOD(Object *, (Object *), o, slot)(o) : NIL;
}
static void drop(Object *o) {
    if (o) METHOD(Dword, (Object *), o, 8)(o);
}
static int bytes_equal(const void *left, const void *right, unsigned n) {
    const Byte *a = left, *b = right;
    for (unsigned i = 0; i < n; ++i) if (a[i] != b[i]) return 0;
    return 1;
}
static int same_key(const Key *a, const Key *b) {
    return a && b && a->type == b->type && a->group == b->group
        && a->instance == b->instance && a->high == b->high;
}
static char normalized(char c) {
    if (c >= 'A' && c <= 'Z') return (char)(c + 'a' - 'A');
    return c == '\\' ? '/' : c;
}
static int text_at(const char *s, unsigned n, unsigned i, const char *literal) {
    while (*literal) {
        if (i >= n || normalized(s[i++]) != *literal++) return 0;
    }
    return 1;
}
static int digit(char c) { return c >= '0' && c <= '9'; }
/* Match the whole parent directory and the complete file name. Normalize only
 * ASCII case and separators; "User00001.1.package" shares its primary's stem. */
static int character_owner(const char *s, unsigned n, Owner *out) {
    if (!s || !n) return 0;
    if (s[n-1] == 0) --n;
    if (n < 24 || n >= sizeof(out->stem) || !text_at(s, n, n-8, ".package")) return 0;
    unsigned file = 0, directory = 0;
    for (unsigned i = 0; i < n; ++i) {
        if (!s[i] || (normalized(s[i]) == '/' && text_at(s,n,i,"/tsdata/"))) return 0;
        if (normalized(s[i]) == '/') { directory = file; file = i+1; }
    }
    if (file - directory != 11 || !text_at(s, n, directory, "characters/")) return 0;
    unsigned pos = n-8;
    while (pos > file && digit(s[pos-1])) --pos;
    if (pos == n-8) return 0;
    unsigned stem = n-8;
    if (pos > file && s[pos-1] == '.') {
        stem = pos-1;
        pos = stem;
        while (pos > file && digit(s[pos-1])) --pos;
        if (pos == stem) return 0;
    }
    if (pos <= file+5 || !text_at(s, n, pos-5, "_user")) return 0;
    for (unsigned i = 0; i < stem; ++i) out->stem[i] = normalized(s[i]);
    out->stem[stem] = 0;
    out->size = stem;
    return 1;
}
static int same_owner(const Owner *a, const Owner *b) {
    return a->size == b->size && a->size && bytes_equal(a->stem, b->stem, a->size);
}
/* LxNR enumerates age/sex face keys. Each individual vector contains the
 * game's 12-byte morph records. A keyed lookup permits different map order. */
static int span_size(const Span *s, unsigned stride, unsigned *size) {
    if (!s) return 0;
    Address a = (Address)s->begin, b = (Address)s->end, c = (Address)s->limit;
    if (b < a || c < b || (!a && c) || b-a > 0x01000000u || (b-a) % stride) return 0;
    *size = (unsigned)(b-a);
    return 1;
}
static const Span *keys(Object *f) { return METHOD(const Span *, (Object *), f, 0x38)(f); }
static const Span *values(Object *f, Dword k) {
    return METHOD(const Span *, (Object *, Dword), f, 0x34)(f, k);
}
static int compare_faces(Object *a, Object *b) {
    if (!a || !b) return a == b;
    const Span *ak = keys(a), *bk = keys(b);
    unsigned na, nb;
    if (!span_size(ak,4,&na) || !span_size(bk,4,&nb)) return -1;
    if (na != nb) return 0;
    for (unsigned i=0; i < na/4; ++i) {
        Dword k = ((const Dword *)ak->begin)[i];
        const Span *av = values(a,k), *bv = values(b,k);
        if (!av) return -1;
        if (!bv) return 0;
        unsigned alen, blen;
        if (!span_size(av,12,&alen) || !span_size(bv,12,&blen)) return -1;
        if (alen != blen || !bytes_equal(av->begin,bv->begin,alen)) return 0;
    }
    return 1;
}
static int valid_face(Object *f) { return f && compare_faces(f,f) == 1; }
static int face_key_matches(Object *face, const Key *wanted) {
    Key actual = {0};
    if (!face) return 0;
    METHOD(void, (Object *, Key *), face, 0x0c)(face,&actual);
    return same_key(wanted,&actual);
}
static Object *get_face(Object *db, const Key *k) {
    Object *o = NIL;
    Byte ok = METHOD(Byte, (Object *, const Key *, Dword, Object **, int, int), db, 0x14)
              (db,k,FACE_IID,&o,0,0);
    if (ok && face_key_matches(o,k) && valid_face(o)) return o;
    drop(o);
    return NIL;
}
static Object *clone_face(Object *f, const Key *k) {
    Object *factory = GLOBAL_OBJECT(0x40f318), *copy = NIL;
    if (!factory || !f) return NIL;
    Byte made = METHOD(Byte, (Object *, Dword, Dword, Object **), factory, 0x0c)
                (factory,FACE_TYPE,FACE_IID,&copy);
    if (made && copy) {
        METHOD(void, (Object *, const Key *), copy, 0x10)(copy,k);
        ((void (THIS *)(Object *,Object *))GAME(0x10516d0))(copy,f);
        if (face_key_matches(copy,k) && compare_faces(f,copy)==1) return copy;
    }
    drop(copy);
    return NIL;
}
static Dword sim_group(Word nid) {
    if (!nid || nid==0xffff) return 0;
    Object *manager=borrow(GLOBAL_OBJECT(0x799a0d),0x28);
    if (!manager) return 0;
    Object *sim=METHOD(Object *, (Object *,int,int),manager,0x40)(manager,(short)nid,1);
    if (!sim || (Word)METHOD(Dword, (Object *),sim,0x20)(sim)!=nid) return 0;
    Object *def=borrow(borrow(sim,0x28),0x10c);
    return def ? METHOD(Dword, (Object *),def,0x2c)(def) : 0;
}
static int get_owner(Object *segment, Owner *owner) {
    GameString path;
    ((void (THIS *)(GameString *))GAME(0x404e47))(&path);
    METHOD(void, (Object *,GameString *),segment,0x2c)(segment,&path);
    Address a=(Address)path.begin, b=(Address)path.end;
    int ok=a && b>=a && b-a<sizeof(owner->stem) && character_owner(path.begin,(unsigned)(b-a),owner);
    ((void (THIS *)(GameString *))GAME(0x4012e6))(&path);
    return ok;
}
/* 1 present, 0 absent, -1 inconsistent or outside this character's file. */
static int load_record(Object *db, Dword group, Dword iid, Record *r) {
    r->key = (Key){ FACE_TYPE,group,iid,0 };
    Byte located=METHOD(Byte, (Object *,const Key *,Dword,Object **),db,0x88)
                 (db,&r->key,SEGMENT_IID,&r->segment);
    r->face=get_face(db,&r->key);
    if (!located || !r->segment)
        return r->segment || r->face ? -1 : 0;
    Byte present=METHOD(Byte, (Object *,const Key *),r->segment,0x50)(r->segment,&r->key);
    if (!present) return r->face ? -1 : 0;
    return r->face && get_owner(r->segment,&r->owner) ? 1 : -1;
}
static int read_faces(Word nid, Faces *s) {
    Dword group=sim_group(nid);
    if (!group || group==0xffffffffu) return 0;
    s->db=GLOBAL_OBJECT(0xcd42b0);
    if (!s->db || load_record(s->db,group,1,&s->genetic)!=1) return 0;
    int cosmetic=load_record(s->db,group,2,&s->cosmetic);
    return cosmetic==0 || (cosmetic==1 && same_owner(&s->genetic.owner,&s->cosmetic.owner));
}
static void close_faces(Faces *s) {
    drop(s->cosmetic.face); drop(s->cosmetic.segment);
    drop(s->genetic.face); drop(s->genetic.segment);
}
static void reset_edit(void) {
    drop(active.genetic); drop(active.cosmetic);
    active.genetic=NIL;
    active.cosmetic=NIL;
    active.ticket=0;
}
static int begin_edit(Word nid, Faces *s) {
    Object *before=clone_face(s->genetic.face,&s->genetic.key);
    Object *old_op=clone_face(s->cosmetic.face,&s->cosmetic.key);
    if (!before || (s->cosmetic.face && !old_op)) {
        drop(before); drop(old_op);
        return FAILED;
    }
    reset_edit();
    active.genetic=before;
    active.cosmetic=old_op;
    active.nid=nid;
    active.group=s->genetic.key.group;
    active.owner=s->genetic.owner;
    serial=serial%32767+1;
    active.ticket=serial;
    return serial;
}
static Byte put(Object *db, Object *face, Object *segment) {
    return METHOD(Byte, (Object *,Object *,Object *),db,0x40)(db,face,segment);
}
static int adopt_face(Faces *s) {
    Record *dst=&s->genetic;
    Object *src=s->cosmetic.face;
    if (!src) return MISSING_FACE;
    int equal=compare_faces(dst->face,src);
    if (equal==1) return ALREADY;
    if (equal<0) return FAILED;
    Object *replacement=clone_face(src,&dst->key);
    if (!replacement) return FAILED;
    Byte reported=put(s->db,replacement,dst->segment);
    Object *readback=get_face(s->db,&dst->key);
    int result=FAILED;
    if (reported && compare_faces(src,readback)==1) {
        result=UPDATED;
    } else if (compare_faces(dst->face,readback)!=1) {
        put(s->db,dst->face,dst->segment);
        Object *restored=get_face(s->db,&dst->key);
        if (compare_faces(dst->face,restored)!=1) result=UNVERIFIED;
        drop(restored);
    }
    drop(readback);
    drop(replacement);
    return result;
}
static int perform(int op, Word nid, int ticket) {
    if (op==FINISH || op==ABANDON) {
        if (!ticket || ticket!=active.ticket || nid!=active.nid) return CONFLICT;
        if (op==ABANDON) { reset_edit(); return SAME; }
    } else if (op!=BEGIN && op!=ADOPT) return FAILED;
    Faces s={0};
    int status=FAILED;
    if (read_faces(nid,&s)) {
        if (op==BEGIN) status=begin_edit(nid,&s);
        else if (op==ADOPT) status=adopt_face(&s);
        else if (s.genetic.key.group!=active.group || !same_owner(&s.genetic.owner,&active.owner)
                 || compare_faces(s.genetic.face,active.genetic)!=1) status=CONFLICT;
        else if (!s.cosmetic.face) status=SAME;
        else {
            int changed=compare_faces(s.cosmetic.face,active.cosmetic);
            status=changed<0 ? FAILED : changed==1 ? SAME : adopt_face(&s);
        }
    }
    if (op==FINISH) reset_edit();
    close_faces(&s);
    return status;
}

#ifndef FACE_TEST
extern void *WIN GetModuleHandleW(const void *);
extern int WIN GetModuleHandleExW(Dword,const void *,void **);
extern int WIN VirtualProtect(void *,Dword,Dword,Dword *);
extern int WIN FlushInstructionCache(void *,const void *,Dword);
static int command(void *lua) {
    Object *vm=((Object **)lua)[-1];
    int (THIS *integer)(Object *,int)=METHOD(int,(Object *,int),vm,0xa4);
    int op=integer(vm,1), nid=integer(vm,2), ticket=integer(vm,3);
    int status=perform(op,(Word)nid,ticket);
    METHOD(void,(Object *,double),vm,0xcc)(vm,(double)status);
    return 1;
}
static Byte register_commands(Object *vm) {
    Byte available=((Byte (*)(Object *))GAME(0x911470))(vm);
    if (available && vm)
        METHOD(void,(Object *,int (*)(void *),const char *),vm,0x150)(vm,command,"MishkaGussyGeneticFace");
    return available;
}
static int uc_profile(const Byte *b) {
    if (!b || *(const Word *)b!=0x5a4d) return 0;
    Dword off=*(const Dword *)(b+60);
    if (off<64 || off>0x1000) return 0;
    const Byte *pe=b+off;
    if (*(const Dword *)pe!=0x4550 || *(const Word *)(pe+4)!=0x14c
        || *(const Word *)(pe+24)!=0x10b || *(const Dword *)(pe+80)<0xc51720) return 0;
    return bytes_equal(b+0x3fe9da,"\x57\xe8\x90\x2a\x11\x00",6)
        && bytes_equal(b+0x511470,"\x56\x8b\x74\x24\x08\x32\xc0\x85\xf6",9)
        && bytes_equal(b+0xc516d0,"\x53\x55\x56\x8b\xd9\x8b\x03\x57\xff\x50\x48",11)
        && bytes_equal(b+0x3f4963,"\xff\x50\x28\x8b\x10\x8b\xc8\xff\x92\x0c\x01\x00\x00",13)
        && bytes_equal(b+0x94a35f,"\x8b\x11\x50\x8b\x44\x24\x1c\x50\xff\x52\x40",11);
}
int WIN DllMain(void *self,unsigned reason,void *reserved) {
    (void)self; (void)reserved;
    if (reason!=1) return 1;
    module=GetModuleHandleW(NIL);
    if (!uc_profile(module)) return 1;
    Byte *site=GAME(0x7fe9db);
    void *pinned=NIL;
    Dword old,unused;
    if (!GetModuleHandleExW(5,(const void *)register_commands,&pinned)) return 1;
    if (VirtualProtect(site,5,0x40,&old)) {
        Dword delta=(Dword)((Address)register_commands-(Address)(site+5));
        for (unsigned i=0; i<4; ++i) site[1+i]=(Byte)(delta>>(8*i));
        VirtualProtect(site,5,old,&unused);
        FlushInstructionCache((void *)-1,site,5);
    }
    return 1;
}
#endif
