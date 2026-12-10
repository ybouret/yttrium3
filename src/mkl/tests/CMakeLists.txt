
Y_CreateTest(mkl
algebra
root
minimize
ode
tao
interpolation
apex
fit
)

Y_LinkLibraries(test-mkl zlibstatic y-mkl)
#target_link_libraries(test-mkl zlibstatic y-mkl)

enable_testing()

Y_UTEST(algebra:mmul)
Y_UTEST(algebra:rank)
Y_UTEST(algebra:lu)
Y_UTEST(algebra:adjoint)
Y_UTEST(algebra:ortho:space)
Y_UTEST(algebra:tridiag)
Y_UTEST(algebra:cyclic)
Y_UTEST(algebra:svd)
Y_UTEST(algebra:xgj)
Y_UTEST(algebra:jacobi)

Y_UTEST(chem)

Y_UTEST(zroot)

Y_UTEST(min:golden)
Y_UTEST(min:api)
Y_UTEST(min:quadratic)

Y_UTEST(ode:rk4)
Y_UTEST(ode:expl)

Y_UTEST(tao:device)
Y_UTEST(tao2)
Y_UTEST(tao3)
Y_UTEST(tao:norm)
Y_UTEST(tao:hypersphere)
Y_UTEST(tao:univocal)
Y_UTEST(tao:orthogonal)
Y_UTEST(tao:orthobase)

Y_UTEST(interpolation:continuous)

Y_UTEST(apex:mul)
Y_UTEST(apex:sqr)

Y_UTEST(fit:variables)
Y_UTEST(fit:in1d)
Y_UTEST(fit:in2d)


