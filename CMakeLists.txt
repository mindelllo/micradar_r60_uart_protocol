cmake_minimum_required(VERSION 3.16)

idf_component_register(
    SRCS "src/radar_60g_message.cpp"
    INCLUDE_DIRS "include"
    REQUIRES log
)
