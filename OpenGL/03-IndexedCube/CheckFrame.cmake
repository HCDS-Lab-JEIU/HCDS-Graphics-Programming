if(CASE STREQUAL "Solution")
  # Front, right and top.
  expect_pixel(330 200 28 184 255)
  expect_pixel(570 200 23 76 207)
  expect_pixel(480 130 115 240 255)
elseif(CASE STREQUAL "Challenge")
  # Left, back and bottom.
  expect_pixel(330 200 255 97 54)
  expect_pixel(570 200 184 54 140)
  expect_pixel(480 400 255 189 59)
else()
  message(FATAL_ERROR "Unknown frame reference.")
endif()
