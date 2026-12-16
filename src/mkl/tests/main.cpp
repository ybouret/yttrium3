#include "y/utest/driver.hpp"


Y_UTEST_DECL(6)
{
    Y_UTEST(algebra_rank);
    Y_UTEST(algebra_mmul);
    Y_UTEST(algebra_lu);
    Y_UTEST(algebra_adjoint);
    Y_UTEST(algebra_ortho_space);
    Y_UTEST(algebra_tridiag);
    Y_UTEST(algebra_cyclic);
    Y_UTEST(algebra_svd);
    Y_UTEST(algebra_xgj);
    Y_UTEST(algebra_jacobi);

    Y_UTEST(chem);

    Y_UTEST(zroot);

    Y_UTEST(min_golden);
    Y_UTEST(min_api);
    Y_UTEST(min_quadratic);

    Y_UTEST(ode_rk4);
    Y_UTEST(ode_expl);

    Y_UTEST(tao_device);
    Y_UTEST(tao1);
    Y_UTEST(tao2);
    Y_UTEST(tao3);
    Y_UTEST(tao_norm);
    Y_UTEST(tao_hypersphere);
    Y_UTEST(tao_univocal);
    Y_UTEST(tao_orthogonal);
    Y_UTEST(tao_orthobase);
    Y_UTEST(tao_krylov);

    Y_UTEST(interpolation_continuous);

    Y_UTEST(apex_mul);
    Y_UTEST(apex_sqr);


    Y_UTEST(fit_variables);
    Y_UTEST(fit_in1d);
    Y_UTEST(fit_in2d);
}
Y_UTEST_EXEC()
