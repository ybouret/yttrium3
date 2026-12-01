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
    unit_t p     = this->PMIN/2; // initial parameter
    size_t cycle = 0;            // current cycle
    size_t n_ok  = 1;            // successive ok steps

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
    const ABSCISSA D2_ini= D2full(S,G,aorg,used);
    if(xml.verbose)
    {
        vars.display(*xml,"# ",aorg,0,xml.space());
    }
    Y_XMLog(xml, "\tD2_ini = " << D2_ini);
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
    Y_XML_Element_Attr(xml,LocalCurvature,Y_XML_Attr(cycle) << Y_XML_Attr(icurv) << Y_XML_Attr(p));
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
        case Straight: break;
        case Expanded: n_ok = 0; break;
        case Singular: Y_XMLog(xml,Core::Failure); return;
    }

    //--------------------------------------------------------------------------
    //
    //
    // Build step from/into beta
    //
    //
    //--------------------------------------------------------------------------
    this->computeStep();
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
        vars.display(*xml,"# ",aend,0,xml.space());
    }


    //--------------------------------------------------------------------------
    //
    //
    // Evaluate trial step
    //
    //
    //--------------------------------------------------------------------------
    const ABSCISSA D2_end = D2(S,F,aend);
    Y_XMLog(xml,"\tD2_end = " << D2_end << " <== " << D2_ini);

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
    Y_XMLog(xml, "# Current OK Steps: " << n_ok);
    if(D2_end<D2_ini)
    {
        Y_XMLog(xml, "# Decreased Score");

        if(true)
        {
            (void) this->optimized(xml,D2_ini,D2_end);
        }
        vars.transfer(aorg,aend);

        const bool cvg = converged(xml);


        if(cvg)
        {
            Y_XMLog(xml, "# Clear " << Core::Success);
            return;
        }
        else
        {
            this->Decrease(p);
            goto FULL;
        }
    }
    else
    {
        Y_XMLog(xml, "# Increased Score");
        const bool cvg = converged(xml);

        if(cvg)
        {
            Y_XMLog(xml, "# Fuzzy " << Core::Success);
            return;
        }
        else
        {
            if(!this->Increase(p))
            {
                Y_XMLog(xml, Core::Failure);
                return;
            }
            n_ok = 0;
            goto CURV;
        }


    }

    

}

