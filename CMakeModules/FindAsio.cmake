# Locate Boost.Asio headers (boost/asio.hpp)
# This module defines
# ASIO_FOUND, if false, do not build the RestHttpDevice plugin
# ASIO_INCLUDE_DIR, where to find the headers
#
# Created by Stephan Maximilian Huber

FIND_PACKAGE(Boost)

FIND_PATH(ASIO_INCLUDE_DIR
  NAMES
    boost/asio.hpp
  PATHS
    ${Boost_INCLUDE_DIRS}
    /usr/include
    /usr/local/include
)

SET(ASIO_FOUND "NO")
IF(ASIO_INCLUDE_DIR)
    SET(ASIO_FOUND "YES")
ENDIF()
