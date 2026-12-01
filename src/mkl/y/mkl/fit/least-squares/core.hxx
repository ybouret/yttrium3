
template <>
LeastSquaresCore<real_t>:: ~LeastSquaresCore() noexcept
{
    Destroy(code);
}

template <>
void LeastSquaresCore<real_t>::  buildLambda() noexcept
{
    const real_t ten = 10;
    Coerce(lambda[0]) = 1;
    for(unit_t i=-1;i>PMIN;--i) Coerce(lambda[i]) = lambda[i+1]/ten;
    for(unit_t i=1;i<=PMAX;++i) Coerce(lambda[i]) = lambda[i-1]*ten;
}

template <>
LeastSquaresCore<real_t>:: LeastSquaresCore() :
code( new Code() ),
beta(),
alpha(),
curv(),
step(),
aini(),
aend(),
atmp(),
lambda( LambdaName, Field::Layout1D(PMIN,PMAX) ),
zero(0),
one(1)
{
    buildLambda();
}

template <>
void LeastSquaresCore<real_t>::  prepareCoreFor(const size_t nvar)
{
    //----------------------------------------------------------
    // prepare beta
    //----------------------------------------------------------
    beta.adjust(nvar);
    beta.ld(zero);

    //----------------------------------------------------------
    // prepare alpha and curv
    //----------------------------------------------------------
    alpha.make(nvar,nvar);
    alpha.ld(zero).diag(one);
    curv.make(nvar,nvar);

    //----------------------------------------------------------
    // prepare other
    //----------------------------------------------------------
    step.adjust(nvar);
    aini.adjust(nvar);
    aend.adjust(nvar);
    atmp.adjust(nvar);

    //----------------------------------------------------------
    // prepare inner additions
    //----------------------------------------------------------
    this->prepareProbeFor(nvar);
}

template <>
void LeastSquaresCore<real_t>:: compileFrom(const Variables      &vars,
                                            const Readable<bool> &used)
{
    Variables::ConstIterator it = vars->begin();
    for(size_t i=vars->size();i>0;--i,++it)
    {
        const Variable &v_i = **it;if(!v_i[used]) continue;
        AdditionType   &sum = *v_i[sumBeta];
        v_i[beta] = sum();

        MatrixRow<AdditionHandle> & sa_i = v_i[sumAlpha];
        MatrixRow<real_t>         & a_i  = v_i[alpha];
        Variables::ConstIterator    jt   = it;
        for(size_t j=i;j>0;--j,++jt)
        {
            const Variable & v_j  = **jt; if(!v_j[used]) continue;
            AdditionType   & sum  = *v_j[sa_i];
            const real_t     a_ij = sum();
            v_j[a_i]        = a_ij;
            v_i[v_j[alpha]] = a_ij;
        }

    }
}

template <>
CurvatureResult LeastSquaresCore<real_t>:: buildCurvature(unit_t &p)
{
    assert(p>=PMIN);
    assert(p<=PMAX);
    assert(code);

    size_t         cycle = 1; SCALE:
    const real_t   scale = one + lambda[p];
    curv.assign(alpha);
    for(size_t i=curv.rows;i>0;--i)
        curv[i][i] *= scale;


    if( code->lu.build(curv) )
        return (1 == cycle) ? Straight : Expanded;

    if(++p>PMAX) return Singular;
    ++cycle;
    goto SCALE;
}

template <>
bool LeastSquaresCore<real_t>:: buildCovariance()
{
    assert(code);
    if(!code->lu.build(alpha))
        return false;
    code->lu.inv(alpha,curv);
    return true;
}


template <>
bool LeastSquaresCore<real_t>:: converged(XML::Log &xml) const
{
    static const char prolog[] = "# Convergence : ";
    for(size_t i=aini.size();i>0;--i)
    {
        if( !AlmostEqual<real_t>::Are(aini[i],aend[i]))
        {
            Y_XMLog(xml,prolog << "FALSE");
            return false;
        }
    }
    Y_XMLog(xml,prolog << "TRUE");
    return true;
}

template <>
bool LeastSquaresCore<real_t>:: Increase(unit_t &p) noexcept
{
    if(++p>PMAX)
        return false;
    else
        return true;
}

template<>
void LeastSquaresCore<real_t>:: Decrease(unit_t &p) noexcept
{
    InSituMax(--p,PMIN);
}


template <>
real_t LeastSquaresCore<real_t>:: optimized(XML::Log &   xml,
                                            const real_t D2_ini,
                                            const real_t D2_end)
{
    assert(code);

    Y_XML_Element_Attr(xml, Optimize, Y_XML_Attr(D2_ini) << Y_XML_Attr(D2_end) );
    Triplet<real_t> U = { zero, zero, one };
    Triplet<real_t> F = { D2_ini, D2_ini, D2_end };

    real_t um = one;
    {
        const Temporary<bool> quiet(xml.verbose,false);
        um = code->opt.find(xml,*this,Minimize::Inside,U,F);
    }
    Y_XMLog(xml, "um     = " << um);
    Y_XMLog(xml, "D2_opt = " << F.b);
    aend.load(atmp);

    return F.b;
}


template <>
void LeastSquaresCore<real_t>:: computeStep()
{
    assert(code);
    code->lu.solve(curv, step.load(beta) );
}


template<>
const Readable<real_t> & LeastSquaresCore<real_t>:: makeTemp(const real_t u) noexcept
{
    Writable<real_t> &temp = atmp;
    const real_t      v = one-u;
    for(size_t i=aini.size();i>0;--i)
    {
        const real_t a0 = aini[i], a1 = aend[i];
        temp[i] = Secure<real_t>(a0,v*a0 + u*a1,a1);
    }
    return temp;
}

template <>
void LeastSquaresCore<real_t>:: computeErrors(XML::Log             & xml,
                                              Writable<real_t>     & aerr,
                                              const Readable<bool> & used,
                                              const Variables      & vars,
                                              const real_t           D2,
                                              const size_t           card)
{

    //--------------------------------------------------------------------------
    //
    //
    // initialize errors
    //
    //
    //--------------------------------------------------------------------------
    aerr.ld(zero);

    Y_XMLog(xml, "D2    = " << D2);
    Y_XMLog(xml, "alpha = " << this->alpha);

    //--------------------------------------------------------------------------
    //
    //
    // compute covariance in curv from alpha
    //
    //
    //--------------------------------------------------------------------------
    if(!this->buildCovariance())
        throw Specific::Exception(ComputeErrors,"invalid covariance matrix");

    Y_XMLog(xml, "covar = " << curv);

    //--------------------------------------------------------------------------
    //
    //
    // compute degree(s) of freedom
    //
    //
    //--------------------------------------------------------------------------
    const size_t     n    = card;
    const size_t     m    = vars.countActive(used);

    Y_XMLog(xml, "# data = " << n);
    Y_XMLog(xml, "# used = " << m);


    if(m>n)
        throw Specific::Exception(ComputeErrors,"not enough d.o.f.");

    const size_t   dof = 1+(n-m);
    const real_t   den = (real_t) dof;

    Y_XMLog(xml, "# dof  = " << dof);

    //--------------------------------------------------------------------------
    //
    //
    // evaluate errors
    //
    //
    //--------------------------------------------------------------------------
    for(Variables::ConstIterator it=vars->begin();it!=vars->end();++it)
    {
        const Variable &var  = **it; if(!var[used]) continue;
        const size_t    iv   = var.indx();
        const real_t    sig2 = D2 * curv[iv][iv] / den;
        const real_t    err2 = sig2/den;
        const real_t    err  = Sqrt<real_t>(err2);
        var[aerr] = err;
        //Y_XMLog(xml, "err_" << var << " = " << err);
    }

    if(xml.verbose)
    {
        vars.display(*xml,"err_",aerr,0,xml.space());
    }


}
