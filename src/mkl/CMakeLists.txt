include_directories(. ../root)

Y_CreateLibrary(y-mkl
y/mkl
y/mkl/algebra
y/mkl/interpolation
y/mkl/derivatives
y/mkl/root
y/mkl/minimize
y/mkl/minimize/quadratic
y/mkl/ode
y/mkl/ode/explicit
y/mkl/tao
y/mkl/tao/device
y/mkl/fit
y/mkl/fit/variable
y/mkl/fit/sample
y/mkl/fit/type
y/mkl/fit/least-squares
y/mkl/algebra/eigen
)

add_subdirectory(tests)
Y_Regression(mkl)
