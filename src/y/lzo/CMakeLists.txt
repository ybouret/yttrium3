project(lzo C)

add_library(y-lzo STATIC minilzo.c)
add_executable(y-lzo-test testmini.c)
target_link_libraries(y-lzo-test y-lzo)

add_custom_command(TARGET y-lzo-test POST_BUILD
    COMMAND y-lzo-test 
    WORKING_DIRECTORY ${HERE}
    COMMENT "Testing LZO"
    VERBATIM
)


Y_ThirdParty(y-zlo)
