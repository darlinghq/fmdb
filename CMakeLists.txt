project(fmdb)

set(sources
	src/fmdb/FMDatabaseAdditions.m
	src/fmdb/FMDatabase.m
	src/fmdb/FMDatabasePool.m
	src/fmdb/FMDatabaseQueue.m
	src/fmdb/FMResultSet.m
)

add_framework(FMDB
	FAT
	CURRENT_VERSION
	PRIVATE
	VERSION "A"
	# macOS CoreFoundation lacks the NSError names, Foundation has them
	LINK_FLAGS "-Wl,-no_implicit_dylibs"

	SOURCES
		${sources}

	DEPENDENCIES
		system
		Foundation
		sqlite3
)



# The ppc slice (opt-in, see cmake/darling_ppc.cmake): the same sources without FMDatabaseQueue and FMDatabasePool,
# which run their work as blocks on dispatch queues (neither existed on Mac OS X 10.5, which the slice is for). The
# sources are compiled from a copy without the annotations that GCC does not know, as for Foundation.
if (DARLING_PPC)
	set(fmdb_ppc_mirror "${CMAKE_CURRENT_BINARY_DIR}/ppc-mirror/fmdb")
	set(cf_ppc_mirror_dir "${CMAKE_BINARY_DIR}/src/external/corefoundation/ppc-mirror")
	set(fnd_ppc_mirror "${CMAKE_BINARY_DIR}/src/external/foundation/ppc-mirror/foundation")
	set(fmdb_ppc_sources
		"${fmdb_ppc_mirror}/fmdb/FMDatabaseAdditions.m"
		"${fmdb_ppc_mirror}/fmdb/FMDatabase.m"
		"${fmdb_ppc_mirror}/fmdb/FMResultSet.m")
	darling_ppc_mirror(fmdb_ppc_mirror_target "${CMAKE_CURRENT_SOURCE_DIR}/src" "${fmdb_ppc_mirror}"
		BYPRODUCTS ${fmdb_ppc_sources})
	darling_ppc_library(FMDB
		SOURCES ${fmdb_ppc_sources}
		COMPILE_DEPENDS "${fmdb_ppc_mirror}.stamp" "${cf_ppc_mirror_dir}/corefoundation.stamp"
			"${fnd_ppc_mirror}.stamp"
		INCLUDE_DIRECTORIES "${fmdb_ppc_mirror}/fmdb"
			"${cf_ppc_mirror_dir}/corefoundation" "${cf_ppc_mirror_dir}/corefoundation/include"
			"${fnd_ppc_mirror}/include" "${fnd_ppc_mirror}/include/Foundation"
		COMPILE_OPTIONS -x objective-c -fnext-runtime -fobjc-exceptions -fconstant-cfstrings
		OUTPUT_NAME FMDB
		INSTALL_NAME /System/Library/PrivateFrameworks/FMDB.framework/Versions/A/FMDB
		LIBRARIES system objc Foundation CoreFoundation sqlite3
		STATIC_LIBGCC)
	add_dependencies(FMDB_ppc fmdb_ppc_mirror_target foundation_ppc_mirror_target cf_ppc_mirror)
	darling_ppc_merge(FMDB FMDB)
endif ()
