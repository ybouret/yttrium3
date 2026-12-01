
inline void err(XML::Log                 & xml,
                Writable<ABSCISSA>       & aerr,
                SampleType               & S,
                GradientType             & G,
                const Readable<ABSCISSA> & aorg,
                const Readable<bool>     & used)
{
    Y_XML_Element(xml,LeastSquaresErrors);
    this->computeErrors(xml, aerr, used, S.vars, D2full(S,G,aorg,used), S.cardinal());
    Y_XMLog(xml,"R2 = " << S.R2() );
}
