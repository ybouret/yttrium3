template <typename TILE,typename ARG1>
struct Summon1
{
    typedef void (*Proc)(TILE&,ARG1&);
    struct         Args {
        Proc   proc;
        ARG1 * arg1;
    };

    static inline void Call(Concurrent::Context &ctx,
                            Device              &dev,
                            Args                &usr)
    {
        assert(usr.proc); assert(usr.arg1);
        TILE &tile = Choose<TILE>::Get(ctx,dev);
        ARG1 &arg1 = *usr.arg1;
        usr.proc(tile,arg1);
    }
};

template <typename TILE,typename ARG1,typename ARG2>
struct Summon2
{
    typedef void (*Proc)(TILE&,ARG1&,ARG2&);
    struct         Args {
        Proc   proc;
        ARG1 * arg1;
        ARG2 * arg2;
    };

    static inline void Call(Concurrent::Context &ctx,
                            Device              &dev,
                            Args                &usr)
    {
        assert(usr.proc); assert(usr.arg1); assert(usr.arg2);
        TILE &tile = Choose<TILE>::Get(ctx,dev);
        ARG1 &arg1 = *usr.arg1;
        ARG2 &arg2 = *usr.arg2;
        usr.proc(tile,arg1,arg2);
    }
};


template <typename TILE,typename ARG1,typename ARG2,typename ARG3>
struct Summon3
{
    typedef void (*Proc)(TILE&,ARG1&,ARG2&,ARG3&);
    struct         Args {
        Proc   proc;
        ARG1 * arg1;
        ARG2 * arg2;
        ARG3 * arg3;
    };

    static inline void Call(Concurrent::Context &ctx,
                            Device              &dev,
                            Args                &usr)
    {
        assert(usr.proc); assert(usr.arg1); assert(usr.arg2); assert(usr.arg3);
        TILE &tile = Choose<TILE>::Get(ctx,dev);
        ARG1 &arg1 = *usr.arg1;
        ARG2 &arg2 = *usr.arg2;
        ARG3 &arg3 = *usr.arg3;
        usr.proc(tile,arg1,arg2,arg3);
    }
};

