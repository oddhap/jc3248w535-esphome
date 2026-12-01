#pragma once

#include "esphome/components/display/display_buffer.h"
#include "driver/ledc.h"
#include "driver/spi_master.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

namespace esphome {
namespace jc3248w535 {

class JC3248W535 : public display::DisplayBuffer {
 public:
  void setup() override;
  void dump_config() override;
  float get_setup_priority() const override;
  void update() override;
  void draw_pixel_at(int x, int y, Color color) override;
  void fill(Color color) override;
  void fast_filled_rectangle(int x, int y, int w, int h, Color color);
  void fast_filled_round(int x, int y, int w, int h, int radius, Color color);
  void fast_filled_circle(int cx, int cy, int radius, Color color) {
    this->fast_filled_round(cx - radius, cy - radius, 2 * radius + 1, 2 * radius + 1, radius, color);
  }
  uint32_t get_last_render_us() const { return this->last_render_us_; }
  uint32_t get_last_flush_us() const { return this->last_flush_us_; }
  // Only for measuring: draw with the old pixel-by-pixel path.
  void set_legacy_draw(bool legacy) { this->legacy_draw_ = legacy; }
  bool is_legacy_draw() const { return this->legacy_draw_; }
  void update_test_marker(int x, int y, bool active);
  void set_backlight_brightness(float brightness);
  float get_backlight_brightness() const { return this->backlight_brightness_; }

  display::DisplayType get_display_type() override { return display::DisplayType::DISPLAY_TYPE_COLOR; }

 protected:
  void draw_absolute_pixel_internal(int x, int y, Color color) override;
  int get_width_internal() override { return 320; }
  int get_height_internal() override { return 480; }

  void fill_span_rect_(int x, int y, int w, int h, uint16_t be565);
  void init_backlight_();
  void init_lcd_();
  void write_display_data_();
  void queue_bitmap_and_wait_(int x, int y, int w, int h, const void *data);
  void flush_logical_rect_(int x, int y, int w, int h);
  void paint_test_background_rect_(int x, int y, int w, int h);
  void paint_test_marker_rect_(int x, int y);
  void ensure_transfer_buffer_(size_t required_bytes);
  static bool color_trans_done_callback_(esp_lcd_panel_io_handle_t panel_io, esp_lcd_panel_io_event_data_t *edata,
                                         void *user_ctx);
  size_t get_buffer_length_() const;

  esp_lcd_panel_handle_t panel_{nullptr};
  esp_lcd_panel_io_handle_t io_handle_{nullptr};
  SemaphoreHandle_t color_trans_done_sem_{nullptr};
  uint8_t *transfer_buffer_{nullptr};
  size_t transfer_buffer_bytes_{0};
  bool test_marker_visible_{false};
  int test_marker_x_{0};
  int test_marker_y_{0};
  uint32_t pixel_ops_since_feed_{0};
  uint32_t last_render_us_{0};
  uint32_t last_flush_us_{0};
  bool legacy_draw_{false};
  float backlight_brightness_{1.0f};
};

}  // namespace jc3248w535
}  // namespace esphome
