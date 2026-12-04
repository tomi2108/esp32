idf_component_register(
    SRCS "main.c"
    "common/dates.c"
    "common/random.c"
    "common/task.c"
    INCLUDE_DIRS "."
    REQUIRES wifi http json 
)
