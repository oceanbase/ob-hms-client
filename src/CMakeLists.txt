set(HIVE_HLL_FILES
    ob_hive_hll_constants.cpp
)
add_library(hive_hll STATIC ${HIVE_HLL_FILES})

set(HIVE_THRIFT_FILES
    FacebookService.cpp
    fb303_types.cpp
    hive_metastore_constants.cpp
    hive_metastore_types.cpp
    ThriftHiveMetastore.cpp
)

add_library(hive_thrift STATIC ${HIVE_THRIFT_FILES})
include_directories(${DEVEL_DIR}/include)