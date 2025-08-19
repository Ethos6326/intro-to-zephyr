# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(sgp40_test2)

target_sources(app PRIVATE

  # Sensirion SGP40 files
  src/drivers/sgp40_i2c.c
  src/drivers/sensirion_i2c.c
  src/drivers/sensirion_common.c
  src/drivers/sensirion_i2c_hal.c
  src/drivers/sgp40_i2c_example_usage.c
  src/drivers/sensirion_gas_index_algorithm.c
)
