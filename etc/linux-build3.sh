#!/bin/sh
ninja -C build-linux-clang rebuild_cache && ninja -C build-linux-clang && \
ninja -C build-linux-gcc   rebuild_cache && ninja -C build-linux-gcc   && \
ninja -C build-linux-icx   rebuild_cache && ninja -C build-linux-icx
