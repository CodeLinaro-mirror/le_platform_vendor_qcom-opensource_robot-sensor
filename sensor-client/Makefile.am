# Makefile.am - Automake script for sensor client

AM_CPPFLAGS = -Werror                           \
              -Wall                             \
              -Wno-unused-parameter             \
              -Wno-unused-variable              \
              -fexceptions                      \
              -I./inc

cpp_sources = src/sensor_client.cpp

cpp_test_sources = src/sensor_client.cpp \
                   src/sensor_client_test.cpp

bin_PROGRAMS =  sensor_client_test
sensor_client_test_SOURCES = $(cpp_test_sources)
sensor_client_test_CC = @CC@
sensor_client_test_CPPFLAGS = $(AM_CPPFLAGS)

# Build sensorclient.so
lib_LTLIBRARIES = libsensor_client.la
libsensor_client_la_CC = @CC@
libsensor_client_la_SOURCES = $(cpp_sources)
libsensor_client_la_CPPFLAGS = $(AM_CPPFLAGS)
libsensor_client_la_LDFLAGS = -shared -version-info 1:0:0

