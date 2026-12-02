//! run algorithm on sample
/**
 \param xml output
 \param S   source sample
 \param F   fit function
 \param G   fit gradient
 \param aorg original/modified parameters
 \param used usage flag
 \param strategy optional fit OR'd strategy
 \return fit result
 */

inline Result operator()(XML::Log                 & xml,
                         SampleType               & S,
                         FunctionType             & F,
                         GradientType             & G,
                         Writable<ABSCISSA>       & aorg,
                         const Readable<bool>     & used,
                         const unsigned             strategy = 0x00)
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
    unit_t p   = this->PMIN/2; // initial parameter
    size_t top = 0;            // current top level

    //--------------------------------------------------------------------------
    //
    //
    // Build full metrics
    //
    //
    //--------------------------------------------------------------------------
FULL:
    ++top;
    Y_XML_Element_Attr(xml,TopLevel,Y_XML_Attr(top) << Y_XML_Attr(p) );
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
    size_t sub = 0;
CURV:
    ++sub;
    Y_XML_Element_Attr(xml,SubLevel,Y_XML_Attr(top) << Y_XML_Attr(sub) << Y_XML_Attr(p));
    const CurvatureResult curvRes = this->buildCurvature(p);
    const char * const    curvUID = CurvatureNamed::Value(curvRes);
    Y_XMLog(xml, "# " << curvUID << " Curvature.");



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
        case Expanded: break;
        case Singular: Y_XMLog(xml,Core::Failure); return SingularData;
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
        Y_XMLog(xml, "# Guess Value:");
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

    if(false)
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
    if(D2_end<D2_ini)
    {
        Y_XMLog(xml, "# Decreased Score");

        if( 0 != (strategy & Strategy::TriggerBacktrack) )
        {
            Y_XML_Element(xml,Minimization);
            (void) this->optimized(xml,D2_ini,D2_end);
            if(xml.verbose)
                vars.display(*xml,"# ",aend,0,xml.space());
        }
        vars.transfer(aorg,aend);
        const bool cvg = converged(xml);


        if(cvg)
        {
            Y_XMLog(xml, "# Clear " << Core::Success);
            return ClearSuccess;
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
            return FuzzySuccess;
        }
        else
        {
            if(!this->Increase(p)) {
                Y_XMLog(xml, Core::Failure);
                return SingularData;
            }
            goto CURV;
        }


    }



}

