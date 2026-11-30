inline void operator()(XML::Log                 & xml,
                       SampleType               & S,
                       FunctionType             & F,
                       GradientType             & G,
                       Writable<ABSCISSA>       & aorg,
                       const Readable<bool>     & used)
{

    Y_XML_Element(xml,LeastSquares);

    //--------------------------------------------------------------------------
    //
    //
    // Link temporary context
    //
    //
    //--------------------------------------------------------------------------
    const Temporary<FunctionType*> tmpF(myF,&F);
    const Temporary<SampleType*>   tmpS(myS,&S);
    const Variables &              vars = S.vars;
    //--------------------------------------------------------------------------
    //
    //
    // Initialize loop parameter
    //
    //
    //--------------------------------------------------------------------------
    unit_t p     = this->PMIN/2;
    size_t cycle = 0;
    size_t score = 0;

    //--------------------------------------------------------------------------
    //
    //
    // Build full metrics
    //
    //
    //--------------------------------------------------------------------------
FULL:
    ++cycle;
    Y_XML_Element_Attr(xml,Full,Y_XML_Attr(cycle) << Y_XML_Attr(p) );
    const ABSCISSA D2_org= D2full(S,G,aorg,used);
    if(xml.verbose)
    {
        vars.display(*xml,"# ",aorg,0,xml.space());
    }
    Y_XMLog(xml, "\tD2_org = " << D2_org);
    const size_t dims = vars.transfer(aini.ld(zero),aorg).size();




    //--------------------------------------------------------------------------
    //
    //
    // Build Curvature
    //
    //
    //--------------------------------------------------------------------------
    size_t icurv = 0;
CURV:
    ++icurv;
    const CurvatureResult curvRes = this->buildCurvature(p);
    const char * const    curvUID = CurvatureNamed::Value(curvRes);
    Y_XMLog(xml, "# " << curvUID << " Curvature @" << cycle << "." << icurv);



    //--------------------------------------------------------------------------
    //
    //
    // Check Curvature
    //
    //
    //--------------------------------------------------------------------------
    switch( curvRes)
    {
        case Straight: ++score; break;
        case Expanded: score=0; break;
        case Singular: Y_XMLog(xml,Core::Failure); return;
    }

    //--------------------------------------------------------------------------
    //
    //
    // Build step from/into beta
    //
    //
    //--------------------------------------------------------------------------
    lu.solve(curv,step.load(beta));
    if(xml.verbose)
        vars.display(*xml,"# d_",step,0,xml.space());


    for(size_t i=dims;i>0;--i)
    {
        aend[i] = aini[i] + step[i];
    }

    // TODO: clip with intervals ?
    if(xml.verbose)
    {
        Y_XMLog(xml, "# Guess Value");
        S.vars.display(*xml,"# ",aend,0,xml.space());
    }


    //--------------------------------------------------------------------------
    //
    //
    // Evaluate trial step
    //
    //
    //--------------------------------------------------------------------------
    const ABSCISSA D2_try = D2(S,F,aend);
    Y_XMLog(xml,"\tD2_try=" << D2_try);

    {
        OutputFile fp("d2.txt");
        for(double u=0;u<1.0;u += 0.01)
        {
            fp("%g %g\n", u, (double) (*this)(u));
        }
    }

    //--------------------------------------------------------------------------
    //
    //
    // Evolution algorithm
    //
    //
    //--------------------------------------------------------------------------
    const bool cvg = converged();
    Y_XMLog(xml, "# Variable Convergence: " << (cvg?"TRUE" : "FALSE") );
    Y_XMLog(xml, "# Current Score=" << score);

    if(D2_try<D2_org)
    {

    }
    else
    {

        if(cvg)
        {
            Y_XMLog(xml, "Fuzzy " << Core::Success);
            return;
        }


    }






#if 0
    if(D2_try<D2_org)
    {

        S.vars.transfer(aorg,aend); // transfer in any case
        if(cvg)
        {
            Y_XMLog(xml, "# Clear " << Core::Success);
            return;
        }
        this->Decrease(p);
        goto FULL;
    }
    else
    {
        if(cvg)
        {
            // return value depends on score
            Y_XMLog(xml, "# Fuzzy " << Core::Success);
            return;
        }

        score = 0;
        if( !this->Increase(p) )
        {
            Y_XMLog(xml,Core::Failure);
            return;
        }
        goto CURV; // retry
    }
#endif





}

