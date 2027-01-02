;; Custom appended helper functions (appended after original defined functions so all existing indices stay unchanged)
  (func $f_world_shop_price (type $t160) (param $desc i32) (param $discount i32) (result i64)
    (local $type i32) (local $rarity i32) (local $raw i32) (local $pct i32) (local $table_ptr i32) (local $base i64) (local $fval f64)
    call $f0429_initPetalTable
    local.get $desc
    i32.const 255
    i32.and
    local.set $type
    local.get $desc
    i32.const 8
    i32.shr_u
    i32.const 255
    i32.and
    local.set $rarity
    block $have_base
      global.get $g_shop_table_ptr
      local.tee $table_ptr
      i32.const 0
      i32.ne
      local.get $type
      i32.const 118
      i32.le_u
      i32.and
      local.get $rarity
      i32.const 9
      i32.le_u
      i32.and
      if $has_table
        local.get $table_ptr
        local.get $type
        i32.const 10
        i32.mul
        local.get $rarity
        i32.add
        i32.const 2
        i32.shl
        i32.add
        i32.load
        local.tee $raw
        i32.const -1
        i32.eq
        if $is_disabled
          i64.const 0
          return
        end
        local.get $raw
        i32.const 0
        i32.ne
        if $has_override
          local.get $raw
          i64.extend_i32_u
          local.set $base
          br $have_base
        end
      end
      block $calc_base (result i64)
        local.get $rarity
        i32.const 3
        i32.shl
        i32.const 444272
        i32.add
        f64.load
        local.get $type
        i32.const 40
        i32.mul
        i32.const 5716272
        i32.add
        f32.load
        f64.promote_f32
        f64.mul
        local.tee $fval
        f64.abs
        f64.const 0x1p+63
        f64.lt
        if $in_range
          local.get $fval
          i64.trunc_f64_s
          br $calc_base
        end
        i64.const -9223372036854775808
      end
      local.tee $base
      i64.const 0
      local.get $base
      i64.const 0
      i64.gt_s
      select
      local.set $base
    end
    local.get $base
    i64.eqz
    if $zero_base
      i64.const 0
      return
    end
    i32.const 0
    local.set $pct
    local.get $discount
    i32.const 1
    i32.eq
    if $disc1
      i32.const 10
      local.set $pct
    else
      local.get $discount
      i32.const 2
      i32.eq
      if $disc2
        i32.const 20
        local.set $pct
      else
        local.get $discount
        i32.const 3
        i32.eq
        if $disc3
          i32.const 50
          local.set $pct
        else
          local.get $discount
          i32.const 101
          i32.sub
          i32.const 98
          i32.le_u
          if $disc_custom
            local.get $discount
            i32.const 100
            i32.sub
            local.set $pct
          end
        end
      end
    end
    local.get $pct
    i32.const 0
    i32.gt_u
    if $apply_disc
      local.get $base
      i32.const 100
      local.get $pct
      i32.sub
      i64.extend_i32_u
      i64.mul
      i64.const 100
      i64.div_u
      local.tee $base
      i64.eqz
      if $min_one
        i64.const 1
        local.set $base
      end
    end
    local.get $base)
  (func $f_world_shop_discount_pct (type $t75) (param $discount i32) (result f64)
    local.get $discount
    i32.const 1
    i32.eq
    if $d1
      f64.const 10.0
      return
    end
    local.get $discount
    i32.const 2
    i32.eq
    if $d2
      f64.const 20.0
      return
    end
    local.get $discount
    i32.const 3
    i32.eq
    if $d3
      f64.const 50.0
      return
    end
    local.get $discount
    i32.const 101
    i32.sub
    i32.const 98
    i32.le_u
    if $d_custom
      local.get $discount
      i32.const 100
      i32.sub
      f64.convert_i32_u
      return
    end
    f64.const 0.0)
  (func $f_world_guild_slot_base (type $t5) (param $base i32) (param $idx i32) (param $stride i32) (result i32)
    local.get $idx
    i32.const 100
    i32.ge_u
    if $hi (result i32)
      local.get $idx
      i32.const 199
      local.get $idx
      i32.const 200
      i32.lt_u
      select
      i32.const 100
      i32.sub
      local.get $stride
      i32.mul
      local.get $base
      i32.const 6840
      i32.add
      i32.add
    else
      local.get $base
      local.get $idx
      local.get $stride
      i32.mul
      i32.add
    end)
  (func $f_world_guild_init_bank1 (type $t1) (param $bank1 i32)
    (local $ptr i32) (local $end i32)
    local.get $bank1
    i32.const 0
    i32.const 6840
    call $f0396_memset
    drop
    local.get $bank1
    i32.const 3568
    i32.add
    local.set $ptr
    local.get $bank1
    i32.const 4768
    i32.add
    local.set $end
    loop $init_nodes
      local.get $ptr
      local.get $ptr
      i32.store offset=4
      local.get $ptr
      local.get $ptr
      i32.store offset=8
      local.get $ptr
      i32.const 12
      i32.add
      local.tee $ptr
      local.get $end
      i32.ne
      br_if $init_nodes
    end)
  (func $f_world_guild_free_bank1 (type $t1) (param $bank1 i32)
    (local $ptr i32) (local $end i32) (local $next i32) (local $prev i32)
    local.get $bank1
    i32.const 5180
    i32.add
    local.set $ptr
    local.get $bank1
    i32.const 6380
    i32.add
    local.set $end
    loop $free_accounts
      local.get $ptr
      i32.load8_s offset=11
      i32.const 0
      i32.lt_s
      if $free_acc_long
        local.get $ptr
        i32.load
        call $f0362_free
      end
      local.get $ptr
      i32.const 12
      i32.add
      local.tee $ptr
      local.get $end
      i32.ne
      br_if $free_accounts
    end
    local.get $bank1
    i32.const 3568
    i32.add
    local.set $ptr
    local.get $bank1
    i32.const 4768
    i32.add
    local.set $end
    loop $unlink_nodes
      local.get $ptr
      i32.load offset=4
      local.tee $next
      local.get $ptr
      i32.load offset=8
      local.tee $prev
      i32.store offset=8
      local.get $prev
      local.get $next
      i32.store offset=4
      local.get $ptr
      i32.const 12
      i32.add
      local.tee $ptr
      local.get $end
      i32.ne
      br_if $unlink_nodes
    end
    local.get $bank1
    i32.const 32
    i32.add
    local.set $ptr
    local.get $bank1
    i32.const 1232
    i32.add
    local.set $end
    loop $free_names
      local.get $ptr
      i32.load8_s offset=11
      i32.const 0
      i32.lt_s
      if $free_name_long
        local.get $ptr
        i32.load
        call $f0362_free
      end
      local.get $ptr
      i32.const 12
      i32.add
      local.tee $ptr
      local.get $end
      i32.ne
      br_if $free_names
    end)
  (func $f_world_guild_rows_ptr (type $t8) (result i32)
    (local $ptr i32)
    global.get $g_guild_rows_200
    local.tee $ptr
    if $ready
      local.get $ptr
      return
    end
    i32.const 465648
    call $f0369_malloc
    local.tee $ptr
    i32.const 0
    i32.const 465648
    call $f0396_memset
    drop
    local.get $ptr
    global.set $g_guild_rows_200
    local.get $ptr)
  (func $f_world_guild_hud_labels_ptr (type $t8) (result i32)
    (local $ptr i32)
    global.get $g_guild_hud_labels_200
    local.tee $ptr
    if $ready
      local.get $ptr
      return
    end
    i32.const 9600
    call $f0369_malloc
    local.tee $ptr
    i32.const 0
    i32.const 9600
    call $f0396_memset
    drop
    local.get $ptr
    global.set $g_guild_hud_labels_200
    local.get $ptr)
  ;; Shared memory bridge & native UI controls for extended Game Settings checkboxes
  ;; and Talents preset 1..5 buttons (zero JS Canvas 2D overlay hooks).
  ;; Bridge layout (total 16384 bytes):
  ;;   0..3:   u32 magic = 0x57554931 ('WUI1')
  ;;   4..7:   u32 version = 1
  ;;   8:      u8  autoSwitchTalents
  ;;   9:      u8  hideLowRarityDrops
  ;;   10:     u8  activePresetSlot (0..4, 255 = none)
  ;;   11:     u8  presetSavedMask (bit 0..4)
  ;;   12..15: u32 settingsDirtySeq (incremented by WASM on native click)
  ;;   16..19: u32 presetActionSeq (incremented by WASM on native click/right-click)
  ;;   20:     u8  presetActionKind (1=left, 2=right, 3=shift+left, 4=alt+right)
  ;;   21:     u8  presetActionSlot (0..4)
  ;;   22:     u8  talentsVisibleFlag (set to 1 by WASM each frame Talents draws)
  ;;   23:     u8  settingsVisibleFlag (set to 1 by WASM each frame GameSettings draws)
  ;;   24..27: u32 stringsGen (incremented by JS when UTF-8 label/tooltip buffers update)
  ;;   28..31: u32 syncedStringsGen (internal WASM cache)
  ;;   32..35: f32 autoSwitchAnim
  ;;   36..39: f32 hideDropsAnim
  ;;   40..47: f64 animLastClock
  ;;   48..51: u32 animInit
  ;;   52..55: u32 hoveredPresetSlot (0..4 or -1)
  ;;   64..103:  f32[10] settingsRowBounds (2 x 5 floats: left, top, right, bottom, activeFlag)
  ;;   112..211: f32[25] talentBtnBounds (5 x 5 floats: left, top, right, bottom, activeFlag)
  ;;   256..1023:   char[256] label0 (autoSwitch), label1 (hideDrops), reserved
  ;;   1024..2303:  char[256] presetTitle[0..4] (5 x 256)
  ;;   2304..3583:  char[256] presetSub[0..4]   (5 x 256)
  ;;   4096..8575:  7 x 640-byte native UiControl instances:
  ;;                [0]=cb0 (+4096), [1]=cb1 (+4736), [2..6]=preset0..4 (+5376,+6016,+6656,+7296,+7936)
  ;;   8704..9983:  19 x 64-byte native StyledText instances:
  ;;                [0..1]=settings labels (+8704,+8768)
  ;;                [2..6]=preset digits "1".."5" (+8832..+9088)
  ;;                [7..11]=preset tooltip titles (+9152..+9408)
  ;;                [12..16]=preset tooltip subs (+9472..+9728)
  (func $f_world_ui_init_control (type $t1) (param $ctrl i32)
    local.get $ctrl
    call $f0730_initGestureControl
    drop
    local.get $ctrl
    i32.const 4428252
    i32.store)
  (func $f_world_ui_set_styled_text (type $t12) (param $st i32) (param $utf8 i32) (param $color_rgb i32) (param $font_size f32)
    (local $len i32) (local $p i32) (local $frame i32)
    ;; Compute C-string length (max 250 bytes)
    i32.const 0
    local.set $len
    block $len_done
      loop $len_loop
        local.get $len
        i32.const 250
        i32.ge_u
        br_if $len_done
        local.get $utf8
        local.get $len
        i32.add
        i32.load8_u
        i32.eqz
        br_if $len_done
        local.get $len
        i32.const 1
        i32.add
        local.set $len
        br $len_loop
      end
    end
    ;; Free previous heap string if SSO high bit (offset 31 sign bit) is set
    local.get $st
    i32.load8_s offset=31
    i32.const 0
    i32.lt_s
    if $free_old
      local.get $st
      i32.load offset=20
      local.tee $p
      if $nonnull
        local.get $p
        call $f0362_free
      end
    end
    ;; Zero the 64-byte StyledText slot before init
    local.get $st
    i32.const 0
    i32.const 64
    call $f0396_memset
    drop
    ;; Prepare fill & stroke RGB on stack
    global.get $g0
    i32.const 16
    i32.sub
    local.tee $frame
    global.set $g0
    local.get $frame
    local.get $color_rgb
    i32.const 255
    i32.and
    i32.store8 offset=0
    local.get $frame
    local.get $color_rgb
    i32.const 8
    i32.shr_u
    i32.const 255
    i32.and
    i32.store8 offset=1
    local.get $frame
    local.get $color_rgb
    i32.const 16
    i32.shr_u
    i32.const 255
    i32.and
    i32.store8 offset=2
    local.get $frame
    i32.const 0
    i32.store offset=4
    local.get $st
    local.get $utf8
    local.get $len
    local.get $font_size
    local.get $frame
    f32.const 0x1.eb851ep-4 (;=0.12;)
    local.get $frame
    i32.const 4
    i32.add
    call $f0402_initStyledText
    drop
    local.get $frame
    i32.const 16
    i32.add
    global.set $g0)
  (func $f_world_ui_bridge_ptr (type $t8) (result i32)
    (local $ptr i32) (local $i i32) (local $frame i32)
    global.get $g_world_ui_bridge_ptr
    local.tee $ptr
    if $ready
      local.get $ptr
      return
    end
    i32.const 32768
    call $f0369_malloc
    local.tee $ptr
    i32.const 0
    i32.const 32768
    call $f0396_memset
    drop
    ;; Magic & version
    local.get $ptr
    i32.const 1465207089
    i32.store offset=0
    local.get $ptr
    i32.const 1
    i32.store offset=4
    local.get $ptr
    i32.const 255
    i32.store8 offset=10
    local.get $ptr
    i32.const -1
    i32.store offset=52
    ;; Initialize 7 native UiControl instances (2 settings checkboxes + 5 talent preset buttons)
    i32.const 0
    local.set $i
    loop $init_ctrls
      local.get $ptr
      i32.const 4096
      i32.add
      local.get $i
      i32.const 640
      i32.mul
      i32.add
      call $f_world_ui_init_control
      local.get $i
      i32.const 1
      i32.add
      local.tee $i
      i32.const 7
      i32.lt_u
      br_if $init_ctrls
    end
    ;; Initialize 9 native UiControl instances (+25216..+30975) for Credits Server Guide + Suggestions + GitHub buttons
    i32.const 0
    local.set $i
    loop $init_guide_ctrls
      local.get $ptr
      i32.const 25216
      i32.add
      local.get $i
      i32.const 640
      i32.mul
      i32.add
      call $f_world_ui_init_control
      local.get $i
      i32.const 1
      i32.add
      local.tee $i
      i32.const 9
      i32.lt_u
      br_if $init_guide_ctrls
    end
    ;; Initialize native Super Craft chat pill control (+10496), enabled=1 (+10240),
    ;; and default label "Super Craft" (+10368 / StyledText +10432, Super green #2bffa3)
    local.get $ptr
    i32.const 10496
    i32.add
    call $f_world_ui_init_control
    local.get $ptr
    i32.const 1
    i32.store8 offset=10240
    local.get $ptr
    i32.const 1701868883
    i32.store offset=10368
    local.get $ptr
    i32.const 1917001842
    i32.store offset=10372
    local.get $ptr
    i32.const 7628385
    i32.store offset=10376
    local.get $ptr
    i32.const 10432
    i32.add
    local.get $ptr
    i32.const 10368
    i32.add
    i32.const 10747691
    f32.const 14.0
    call $f_world_ui_set_styled_text
    ;; Initialize default digit StyledTexts "1".."5" at bridge + 8832 + i*64
    global.get $g0
    i32.const 16
    i32.sub
    local.tee $frame
    global.set $g0
    i32.const 0
    local.set $i
    loop $init_digits
      local.get $frame
      i32.const 49
      local.get $i
      i32.add
      i32.store8 offset=0
      local.get $frame
      i32.const 0
      i32.store8 offset=1
      local.get $ptr
      i32.const 8832
      i32.add
      local.get $i
      i32.const 64
      i32.mul
      i32.add
      local.get $frame
      i32.const 16777215
      f32.const 14.0
      call $f_world_ui_set_styled_text
      local.get $i
      i32.const 1
      i32.add
      local.tee $i
      i32.const 5
      i32.lt_u
      br_if $init_digits
    end
    local.get $frame
    i32.const 16
    i32.add
    global.set $g0
    local.get $ptr
    global.set $g_world_ui_bridge_ptr
    local.get $ptr)
  (func $f_world_ui_sync_strings (type $t1) (param $bridge i32)
    (local $gen i32) (local $i i32)
    local.get $bridge
    i32.load offset=24
    local.tee $gen
    local.get $bridge
    i32.load offset=28
    i32.eq
    if $up_to_date
      return
    end
    local.get $bridge
    local.get $gen
    i32.store offset=28
    ;; Rebuild settings labels [0..1] (16px white, black stroke 0.12)
    local.get $bridge
    i32.const 8704
    i32.add
    local.get $bridge
    i32.const 256
    i32.add
    i32.const 16777215
    f32.const 16.0
    call $f_world_ui_set_styled_text
    local.get $bridge
    i32.const 8768
    i32.add
    local.get $bridge
    i32.const 512
    i32.add
    i32.const 16777215
    f32.const 16.0
    call $f_world_ui_set_styled_text)
  (func $f_world_ui_translate_ctx (type $t33) (param $ctx i32) (param $dx f32) (param $dy f32)
    (local $a f32) (local $b f32) (local $c f32) (local $d f32)
    local.get $ctx
    i32.const 1
    i32.store8 offset=48
    local.get $ctx
    f32.load offset=0
    local.set $a
    local.get $ctx
    f32.load offset=4
    local.set $b
    local.get $ctx
    f32.load offset=8
    local.set $c
    local.get $ctx
    f32.load offset=12
    local.set $d
    local.get $ctx
    local.get $ctx
    f32.load offset=16
    local.get $a
    local.get $dx
    f32.mul
    local.get $c
    local.get $dy
    f32.mul
    f32.add
    f32.add
    f32.store offset=16
    local.get $ctx
    local.get $ctx
    f32.load offset=20
    local.get $b
    local.get $dx
    f32.mul
    local.get $d
    local.get $dy
    f32.mul
    f32.add
    f32.add
    f32.store offset=20)
  (func $f_world_ui_register_rect_control (type $t100) (param $ctx i32) (param $ctrl i32) (param $frame_buf i32) (param $x f32) (param $y f32) (param $w f32) (param $h f32)
    ;; Builds a transformed rect path in $frame_buf (needs 448 bytes), registers $ctrl with $f0426_registerFrameControl, and cleans up temp path.
    (local $tmp i32) (local $rc i32)
    local.get $frame_buf
    local.get $ctx
    local.get $x
    local.get $y
    local.get $w
    local.get $h
    call $f0418_buildTransformedRectPath
    local.get $ctrl
    i32.const 1
    i32.store8 offset=628
    local.get $ctrl
    local.get $frame_buf
    call $f0426_registerFrameControl
    block $c1
      local.get $frame_buf
      i32.load8_u offset=428
      i32.eqz
      br_if $c1
      local.get $frame_buf
      i32.load offset=424
      local.tee $tmp
      i32.const -1
      i32.eq
      br_if $c1
      local.get $tmp
      call $f0372_canvas_releasePath
      local.get $frame_buf
      i32.const -1
      i32.store offset=424
    end
    block $c2
      local.get $frame_buf
      i32.load8_u offset=420
      i32.eqz
      br_if $c2
      local.get $frame_buf
      i32.load offset=412
      local.tee $tmp
      i32.eqz
      br_if $c2
      local.get $tmp
      local.get $tmp
      i32.load
      local.tee $rc
      i32.const 1
      i32.sub
      i32.store
      local.get $rc
      i32.const 1
      i32.ne
      br_if $c2
      local.get $tmp
      i32.const 4
      i32.add
      call $f0371_releaseOwnedEntries
      local.get $tmp
      call $f0362_free
    end
    block $c3
      local.get $frame_buf
      i32.load8_u offset=388
      i32.const 1
      i32.and
      i32.eqz
      br_if $c3
      local.get $frame_buf
      i32.load offset=380
      local.tee $tmp
      i32.eqz
      br_if $c3
      local.get $tmp
      call $f0362_free
    end
    block $c4
      local.get $frame_buf
      i32.load8_u offset=312
      i32.const 1
      i32.and
      i32.eqz
      br_if $c4
      local.get $frame_buf
      i32.load offset=304
      local.tee $tmp
      i32.eqz
      br_if $c4
      local.get $tmp
      call $f0362_free
    end
    block $c5
      local.get $frame_buf
      i32.load8_u offset=268
      i32.const 1
      i32.and
      i32.eqz
      br_if $c5
      local.get $frame_buf
      i32.load offset=260
      local.tee $tmp
      i32.eqz
      br_if $c5
      local.get $tmp
      call $f0362_free
    end)
  ;; Draws a single native Settings checkbox row (row_index=0 -> Auto-switch talents in Controls,
  ;; row_index=1 -> Hide drops below Legendary in Game) and sets the matching bit in bridge+23.
  (func $f_world_draw_settings_checkbox (type $t69) (param $ctx i32) (param $row_y f32) (param $i i32)
    (local $bridge i32) (local $frame i32) (local $ctrl i32) (local $st i32)
    (local $now f64) (local $dt f64) (local $alpha f64) (local $cur f64) (local $target f64)
    (local $anim f32) (local $inner f32) (local $half f32) (local $text_w f32)
    (local $saved0 i64) (local $saved8 i64) (local $saved16 i64)
    (local $m_a f32) (local $m_d f32) (local $m_e f32) (local $m_f f32) (local $bptr i32)
    call $f_world_ui_bridge_ptr
    local.set $bridge
    local.get $bridge
    call $f_world_ui_sync_strings
    local.get $bridge
    local.get $bridge
    i32.load8_u offset=23
    i32.const 1
    local.get $i
    i32.shl
    i32.or
    i32.store8 offset=23
    ;; Compute smooth exponential animation factor matching native checkboxes (-0.0306495 * dt_ms)
    call $f0375_readClock
    local.set $now
    local.get $bridge
    i32.load offset=48
    if $has_clock
      local.get $now
      local.get $bridge
      f64.load offset=40
      f64.sub
      f64.const 0.0
      f64.max
      f64.const -0.0306495
      f64.mul
      call $f0392_expm1
      f64.neg
      f64.const 1.0
      f64.min
      local.set $alpha
    else
      local.get $bridge
      i32.const 1
      i32.store offset=48
      f64.const 1.0
      local.set $alpha
    end
    local.get $bridge
    local.get $now
    f64.store offset=40
    ;; Save current canvas affine transform (24 bytes)
    local.get $ctx
    i64.load offset=0
    local.set $saved0
    local.get $ctx
    i64.load offset=8
    local.set $saved8
    local.get $ctx
    i64.load offset=16
    local.set $saved16
    global.get $g0
    i32.const 512
    i32.sub
    local.tee $frame
    global.set $g0
    ;; Prepare RGB colors on stack: [464]=#666666, [468]=#333333, [472]=#dddddd
    local.get $frame
    i32.const 6710886 ;; 0x666666
    i32.store offset=464
    local.get $frame
    i32.const 3355443 ;; 0x333333
    i32.store offset=468
    local.get $frame
    i32.const 14540253 ;; 0xdddddd
    i32.store offset=472
    ;; Control = bridge + 4096 + i * 640; StyledText = bridge + 8704 + i * 64
    local.get $bridge
    i32.const 4096
    i32.add
    local.get $i
    i32.const 640
    i32.mul
    i32.add
    local.set $ctrl
    local.get $bridge
    i32.const 8704
    i32.add
    local.get $i
    i32.const 64
    i32.mul
    i32.add
    local.set $st
    ;; Check native click on this row's control (frame == 5438104 && (mouseUp440 || touch512))
    block $no_click
      local.get $ctrl
      i32.load offset=448
      i32.const 5438104
      i32.load
      i32.ne
      br_if $no_click
      local.get $ctrl
      i32.load8_u offset=440
      local.get $ctrl
      i32.load offset=512
      i32.or
      i32.eqz
      br_if $no_click
      ;; Toggle preference byte at bridge + 8 + i and bump settingsDirtySeq
      local.get $bridge
      i32.const 8
      i32.add
      local.get $i
      i32.add
      local.get $bridge
      i32.const 8
      i32.add
      local.get $i
      i32.add
      i32.load8_u
      i32.const 1
      i32.xor
      i32.store8
      local.get $bridge
      local.get $bridge
      i32.load offset=12
      i32.const 1
      i32.add
      i32.store offset=12
    end
    ;; Smoothly update checkbox fill progress (0..1)
    f64.const 1.0
    f64.const 0.0
    local.get $bridge
    i32.const 8
    i32.add
    local.get $i
    i32.add
    i32.load8_u
    select
    local.set $target
    local.get $bridge
    i32.const 32
    i32.add
    local.get $i
    i32.const 2
    i32.shl
    i32.add
    f32.load
    f64.promote_f32
    local.set $cur
    local.get $cur
    local.get $target
    local.get $cur
    f64.sub
    local.get $alpha
    f64.mul
    f64.add
    f32.demote_f64
    local.tee $anim
    local.set $anim
    local.get $bridge
    i32.const 32
    i32.add
    local.get $i
    i32.const 2
    i32.shl
    i32.add
    local.get $anim
    f32.store
    ;; Restore base transform, then translate to checkbox center (17.5, row_y + 17.5)
    local.get $ctx
    local.get $saved0
    i64.store offset=0
    local.get $ctx
    local.get $saved8
    i64.store offset=8
    local.get $ctx
    local.get $saved16
    i64.store offset=16
    local.get $ctx
    f32.const 17.5
    local.get $row_y
    f32.const 17.5
    f32.add
    call $f_world_ui_translate_ctx
    ;; Draw native 25x25 checkbox: lineWidth=4, lineJoin=round, #666666 fill, #333333 stroke
    local.get $ctx
    f32.const 4.0
    f32.store offset=60
    local.get $ctx
    i32.load offset=228
    f32.const 4.0
    call $f0411_canvas_setLineWidth
    local.get $ctx
    i32.load8_u offset=56
    i32.const 1
    i32.ne
    if $set_join
      local.get $ctx
      i32.const 1
      i32.store8 offset=56
      local.get $ctx
      i32.load offset=228
      i32.const 1
      call $f0428_canvas_setLineJoin
    end
    local.get $ctx
    i32.load offset=228
    call $f0376_canvas_beginPath
    local.get $ctx
    call $f0368_syncCanvasTransform
    local.get $ctx
    i32.load offset=228
    f32.const -12.5
    f32.const -12.5
    f32.const 25.0
    f32.const 25.0
    call $f0449_canvas_rect
    local.get $ctx
    local.get $frame
    i32.const 464
    i32.add
    call $f0374_applyFillColor
    local.get $ctx
    local.get $frame
    i32.const 468
    i32.add
    call $f0407_applyStrokeColor
    local.get $ctx
    i32.load offset=228
    call $f0391_canvas_fill
    local.get $ctx
    call $f0368_syncCanvasTransform
    local.get $ctx
    i32.load offset=228
    call $f0414_canvas_stroke
    ;; Draw inner animated #dddddd square (20 * anim)
    local.get $anim
    f32.const 0.005
    f32.gt
    if $draw_inner
      local.get $anim
      f32.const 20.0
      f32.mul
      local.tee $inner
      f32.const -0.5
      f32.mul
      local.set $half
      local.get $ctx
      i32.load offset=228
      call $f0376_canvas_beginPath
      local.get $ctx
      call $f0368_syncCanvasTransform
      local.get $ctx
      i32.load offset=228
      local.get $half
      local.get $half
      local.get $inner
      local.get $inner
      call $f0449_canvas_rect
      local.get $ctx
      local.get $frame
      i32.const 472
      i32.add
      call $f0374_applyFillColor
      local.get $ctx
      i32.load offset=228
      call $f0391_canvas_fill
    end
    ;; Measure label width so full checkbox + label row is clickable (native UX improvement)
    local.get $st
    call $f0389_measureTextWidthCached
    local.set $text_w
    ;; Register native hit-box covering checkbox (-12.5..12.5) and label (22.5..22.5+text_w+8)
    local.get $ctx
    local.get $ctrl
    local.get $frame
    f32.const -14.5
    f32.const -14.5
    f32.const 42.0
    local.get $text_w
    f32.add
    f32.const 29.0
    call $f_world_ui_register_rect_control
    ;; Record screen-space bounds in bridge + 64 + i * 20 for E2E/inspection
    local.get $ctx
    f32.load offset=0
    local.set $m_a
    local.get $ctx
    f32.load offset=12
    local.set $m_d
    local.get $ctx
    f32.load offset=16
    local.set $m_e
    local.get $ctx
    f32.load offset=20
    local.set $m_f
    local.get $bridge
    i32.const 64
    i32.add
    local.get $i
    i32.const 20
    i32.mul
    i32.add
    local.tee $bptr
    local.get $m_e
    f32.const 14.5
    local.get $m_a
    f32.mul
    f32.sub
    f32.store offset=0
    local.get $bptr
    local.get $m_f
    f32.const 14.5
    local.get $m_d
    f32.mul
    f32.sub
    f32.store offset=4
    local.get $bptr
    local.get $m_e
    f32.const 27.5
    local.get $text_w
    f32.add
    local.get $m_a
    f32.mul
    f32.add
    f32.store offset=8
    local.get $bptr
    local.get $m_f
    f32.const 14.5
    local.get $m_d
    f32.mul
    f32.add
    f32.store offset=12
    local.get $bptr
    f32.const 1.0
    f32.store offset=16
    ;; Translate to label origin: restore base transform, then (40.0, row_y + 6.3)
    local.get $ctx
    local.get $saved0
    i64.store offset=0
    local.get $ctx
    local.get $saved8
    i64.store offset=8
    local.get $ctx
    local.get $saved16
    i64.store offset=16
    local.get $ctx
    f32.const 40.0
    local.get $row_y
    f32.const 6.3
    f32.add
    call $f_world_ui_translate_ctx
    local.get $st
    local.get $ctx
    call $f0401_drawStyledText
    ;; Restore original canvas transform
    local.get $ctx
    local.get $saved0
    i64.store offset=0
    local.get $ctx
    local.get $saved8
    i64.store offset=8
    local.get $ctx
    local.get $saved16
    i64.store offset=16
    local.get $ctx
    i32.const 1
    i32.store8 offset=48
    local.get $frame
    i32.const 512
    i32.add
    global.set $g0)
  ;; Draws "Hide drops below Legendary" (row 1) inside Settings -> Game right below Equip drops.
  (func $f_world_draw_extra_game_settings (type $t18) (param $ctx i32) (param $start_y f32)
    local.get $ctx
    local.get $start_y
    i32.const 1
    call $f_world_draw_settings_checkbox)
  ;; Draws "Auto-switch talents" (row 0) inside Settings -> Controls right below the last control option.
  (func $f_world_draw_extra_control_settings (type $t18) (param $ctx i32) (param $start_y f32)
    local.get $ctx
    local.get $start_y
    i32.const 0
    call $f_world_draw_settings_checkbox)
  ;; Draws the 5 native Talents preset buttons ("1".."5") directly beneath the red X close button
  ;; inside the Talents panel, using native $f0470_drawRoundedControl, $f0401_drawStyledText,
  ;; native hover/left/right/shift+left/alt+right input, and native dark rounded tooltip.
  ;; Called right after $f0759_fillMirroredCrossMarker while $ctx origin is at the top-left of X!
  (func $f_world_draw_talent_preset_buttons (type $t18) (param $ctx i32) (param $close_size f32)
    (local $bridge i32) (local $frame i32) (local $slot i32) (local $ctrl i32) (local $st i32)
    (local $btn_y f32) (local $step_y f32) (local $gap_top f32) (local $gap_btn f32)
    (local $saved0 i64) (local $saved8 i64) (local $saved16 i64)
    (local $saved_mask i32) (local $active_slot i32) (local $is_saved i32) (local $is_active i32)
    (local $frame_id i32) (local $hovered_slot i32) (local $hovered_y f32)
    (local $digit_w f32) (local $digit_x f32) (local $digit_y f32) (local $font_size f32)
    (local $tip_title_st i32) (local $tip_sub_st i32) (local $w1 f32) (local $w2 f32)
    (local $tip_w f32) (local $tip_h f32) (local $tip_x f32) (local $tip_y f32)
    (local $prev_alpha f64) (local $m_a f32) (local $m_d f32) (local $m_e f32) (local $m_f f32) (local $bptr i32)
    call $f_world_ui_bridge_ptr
    local.set $bridge
    local.get $bridge
    call $f_world_ui_sync_strings
    local.get $bridge
    i32.const 1
    i32.store8 offset=22
    local.get $bridge
    i32.load8_u offset=10
    local.set $active_slot
    local.get $bridge
    i32.load8_u offset=11
    local.set $saved_mask
    i32.const 5438104
    i32.load
    local.set $frame_id
    i32.const -1
    local.set $hovered_slot
    ;; Save current transform (which has origin at top-left of the red X close button)
    local.get $ctx
    i64.load offset=0
    local.set $saved0
    local.get $ctx
    i64.load offset=8
    local.set $saved8
    local.get $ctx
    i64.load offset=16
    local.set $saved16
    ;; Geometry matching native X button ($close_size is 25 on desktop, 50 on mobile):
    ;; gap below X = close_size * 0.36 (9 on desktop), gap between buttons = close_size * 0.32 (8 on desktop)
    local.get $close_size
    f32.const 0.36
    f32.mul
    local.set $gap_top
    local.get $close_size
    f32.const 0.32
    f32.mul
    local.set $gap_btn
    local.get $close_size
    local.get $gap_btn
    f32.add
    local.set $step_y
    ;; Digit font size = close_size * 0.56 (14 on desktop, 28 on mobile)
    local.get $close_size
    f32.const 0.56
    f32.mul
    local.set $font_size
    global.get $g0
    i32.const 64
    i32.sub
    local.tee $frame
    global.set $g0
    i32.const 0
    local.set $slot
    loop $btn_loop
      local.get $close_size
      local.get $gap_top
      f32.add
      local.get $slot
      f32.convert_i32_u
      local.get $step_y
      f32.mul
      f32.add
      local.set $btn_y
      ;; Control = bridge + 5376 + slot * 640
      local.get $bridge
      i32.const 5376
      i32.add
      local.get $slot
      i32.const 640
      i32.mul
      i32.add
      local.set $ctrl
      local.get $saved_mask
      local.get $slot
      i32.shr_u
      i32.const 1
      i32.and
      local.set $is_saved
      local.get $is_saved
      local.get $active_slot
      local.get $slot
      i32.eq
      i32.and
      local.set $is_active
      ;; Check native left-click / tap event from previous frame's hit-test (no right-click, no hover tooltip)
      local.get $ctrl
      i32.load offset=448
      local.get $frame_id
      i32.eq
      if $ctrl_cur_frame
        ;; Left click (mouseUp +440 or touchTap +512)
        local.get $ctrl
        i32.load8_u offset=440
        local.get $ctrl
        i32.load offset=512
        i32.or
        if $left_clicked
          local.get $bridge
          i32.const 1 ;; left click = switch/activate slot
          i32.store8 offset=20
          local.get $bridge
          local.get $slot
          i32.store8 offset=21
          local.get $bridge
          local.get $bridge
          i32.load offset=16
          i32.const 1
          i32.add
          i32.store offset=16
        end
      end
      ;; Pick native florr.io blue button RGB (stored at frame+0):
      ;; active: #518fc5 (81, 143, 197), normal: #5a9fdb (90, 159, 219)
      ;; ($f0470_drawRoundedControl automatically brightens on hover and darkens the border!)
      local.get $is_active
      if $color_active
        local.get $frame
        i32.const 81
        i32.store8 offset=0
        local.get $frame
        i32.const 143
        i32.store8 offset=1
        local.get $frame
        i32.const 197
        i32.store8 offset=2
      else
        local.get $frame
        i32.const 90
        i32.store8 offset=0
        local.get $frame
        i32.const 159
        i32.store8 offset=1
        local.get $frame
        i32.const 219
        i32.store8 offset=2
      end
      ;; Restore transform to X top-left and draw rounded button + register hit path via native $f0470_drawRoundedControl
      local.get $ctx
      local.get $saved0
      i64.store offset=0
      local.get $ctx
      local.get $saved8
      i64.store offset=8
      local.get $ctx
      local.get $saved16
      i64.store offset=16
      local.get $ctx
      i32.const 1
      i32.store8 offset=48
      local.get $ctx
      local.get $ctrl
      local.get $frame
      f32.const 4.0 ;; border width (same as X)
      f32.const 4.0 ;; corner radius (same as X)
      f32.const 0.0
      local.get $btn_y
      local.get $close_size
      local.get $close_size
      i32.const 1   ;; register native UiControl hit path
      i32.const 0   ;; not forced-pressed
      call $f0470_drawRoundedControl
      ;; Record screen-space bounds in bridge + 112 + slot * 20 for E2E/inspection
      local.get $ctx
      f32.load offset=0
      local.set $m_a
      local.get $ctx
      f32.load offset=12
      local.set $m_d
      local.get $ctx
      f32.load offset=16
      local.set $m_e
      local.get $ctx
      f32.load offset=20
      local.set $m_f
      local.get $bridge
      i32.const 112
      i32.add
      local.get $slot
      i32.const 20
      i32.mul
      i32.add
      local.tee $bptr
      local.get $m_e
      f32.store offset=0
      local.get $bptr
      local.get $m_f
      local.get $btn_y
      local.get $m_d
      f32.mul
      f32.add
      f32.store offset=4
      local.get $bptr
      local.get $m_e
      local.get $close_size
      local.get $m_a
      f32.mul
      f32.add
      f32.store offset=8
      local.get $bptr
      local.get $m_f
      local.get $btn_y
      local.get $close_size
      f32.add
      local.get $m_d
      f32.mul
      f32.add
      f32.store offset=12
      local.get $bptr
      f32.const 1.0
      f32.store offset=16
      ;; Update digit StyledText font size & fill color (active=#ffdf48, saved=#ffffff, empty=#dceeff)
      local.get $bridge
      i32.const 8832
      i32.add
      local.get $slot
      i32.const 64
      i32.mul
      i32.add
      local.set $st
      local.get $st
      f32.load offset=44
      local.get $font_size
      f32.ne
      if $resize_digit
        local.get $st
        local.get $font_size
        f32.store offset=44
        local.get $st
        i32.const 0
        i32.store8 offset=4 ;; invalidate cached width
      end
      local.get $is_active
      if $digit_gold
        local.get $st
        i32.const 255
        i32.store8 offset=32
        local.get $st
        i32.const 223
        i32.store8 offset=33
        local.get $st
        i32.const 72
        i32.store8 offset=34
      else
        local.get $is_saved
        if $digit_white
          local.get $st
          i32.const 255
          i32.store8 offset=32
          local.get $st
          i32.const 255
          i32.store8 offset=33
          local.get $st
          i32.const 255
          i32.store8 offset=34
        else
          local.get $st
          i32.const 220
          i32.store8 offset=32
          local.get $st
          i32.const 238
          i32.store8 offset=33
          local.get $st
          i32.const 255
          i32.store8 offset=34
        end
      end
      ;; Center digit StyledText inside button (0, btn_y, close_size, close_size)
      ;; Note: $f0401_drawStyledText adds f32(trunc(fontSize * 0.12 * 2.0) << 1) stroke padding.
      local.get $st
      call $f0389_measureTextWidthCached
      local.get $font_size
      f32.const 0x1.eb851ep-4 (;=0.12;)
      f32.mul
      f32.const 2.0
      f32.mul
      i32.trunc_f32_s
      i32.const 1
      i32.shl
      f32.convert_i32_s
      f32.add
      local.set $digit_w
      local.get $close_size
      local.get $digit_w
      f32.sub
      f32.const 0.5
      f32.mul
      local.set $digit_x
      local.get $btn_y
      local.get $close_size
      local.get $font_size
      f32.const 1.4
      f32.mul
      f32.sub
      f32.const 0.5
      f32.mul
      f32.add
      local.set $digit_y
      local.get $ctx
      local.get $digit_x
      local.get $digit_y
      call $f_world_ui_translate_ctx
      local.get $st
      local.get $ctx
      call $f0401_drawStyledText
      local.get $slot
      i32.const 1
      i32.add
      local.tee $slot
      i32.const 5
      i32.lt_u
      br_if $btn_loop
    end
    ;; Clear hovered slot (no hover tooltip on talent preset buttons)
    local.get $bridge
    i32.const -1
    i32.store offset=52
    ;; Restore original transform cleanly
    local.get $ctx
    local.get $saved0
    i64.store offset=0
    local.get $ctx
    local.get $saved8
    i64.store offset=8
    local.get $ctx
    local.get $saved16
    i64.store offset=16
    local.get $ctx
    i32.const 1
    i32.store8 offset=48
    local.get $frame
    i32.const 64
    i32.add
    global.set $g0)
  ;; Assign a UTF-8 C-string to an existing native StyledText (+4 widthValid, +16 spriteValid,
  ;; +20 libc++ SSO std::string) only when bytes differ so native sprite caching stays hot.
  (func $f_world_assign_styled_text_cstr (type $t0) (param $st i32) (param $cstr i32)
    (local $new_len i32) (local $is_long i32) (local $cur_len i32) (local $cur_ptr i32)
    i32.const 0
    local.set $new_len
    block $len_done
      loop $len_loop
        local.get $new_len
        i32.const 250
        i32.ge_u
        br_if $len_done
        local.get $cstr
        local.get $new_len
        i32.add
        i32.load8_u
        i32.eqz
        br_if $len_done
        local.get $new_len
        i32.const 1
        i32.add
        local.set $new_len
        br $len_loop
      end
    end
    local.get $st
    i32.load8_s offset=31
    i32.const 0
    i32.lt_s
    local.tee $is_long
    if $long_str
      local.get $st
      i32.load offset=24
      local.set $cur_len
      local.get $st
      i32.load offset=20
      local.set $cur_ptr
    else
      local.get $st
      i32.load8_u offset=31
      local.set $cur_len
      local.get $st
      i32.const 20
      i32.add
      local.set $cur_ptr
    end
    local.get $cur_len
    local.get $new_len
    i32.eq
    if $same_len
      local.get $new_len
      i32.eqz
      if $both_empty
        return
      end
      local.get $cur_ptr
      local.get $cstr
      local.get $new_len
      call $f0378_memcmp
      i32.eqz
      if $identical
        return
      end
    end
    local.get $st
    i32.const 0
    i32.store8 offset=4
    local.get $st
    i32.const 0
    i32.store8 offset=16
    local.get $st
    i32.const 20
    i32.add
    local.get $cstr
    local.get $new_len
    call $f0415_assignStringBytes)
  ;; Copy an existing native StyledText string (+20 SSO std::string) into a C-string buffer.
  (func $f_world_copy_styled_text_cstr (type $t3) (param $st i32) (param $dst i32) (param $max_len i32)
    (local $cur_len i32) (local $cur_ptr i32) (local $copy_len i32)
    local.get $st
    i32.load8_s offset=31
    i32.const 0
    i32.lt_s
    if $long_str
      local.get $st
      i32.load offset=24
      local.set $cur_len
      local.get $st
      i32.load offset=20
      local.set $cur_ptr
    else
      local.get $st
      i32.load8_u offset=31
      local.set $cur_len
      local.get $st
      i32.const 20
      i32.add
      local.set $cur_ptr
    end
    local.get $cur_len
    local.get $max_len
    local.get $cur_len
    local.get $max_len
    i32.lt_u
    select
    local.tee $copy_len
    if $has_bytes
      local.get $dst
      local.get $cur_ptr
      local.get $copy_len
      call $f0365_memcpy
      drop
    end
    local.get $dst
    local.get $copy_len
    i32.add
    i32.const 0
    i32.store8)
  ;; Draw the native "Super Craft" chat filter pill immediately after the 4th native chat
  ;; channel pill (Whisper) using native canvas roundRect, 25x25 checkbox, StyledText, and UiControl.
  ;; Shared fields inside $g_world_ui_bridge_ptr:
  ;;   10240: u8  sc_enabled (default 1)
  ;;   10241: u8  sc_seen (set to 1 each frame pill draws)
  ;;   10244: u32 sc_toggle_seq (bumped by WASM on native click)
  ;;   10248: u32 sc_label_gen (bumped by JS when sc_label_utf8 changes)
  ;;   10252: u32 sc_label_synced_gen
  ;;   10256: f32 sc_anim
  ;;   10264: f64 sc_last_clock
  ;;   10272: u8  sc_anim_init
  ;;   10280..10299: f32[5] sc_pill_rect (left, top, right, bottom, active)
  ;;   10304..10323: f32[5] sc_box_rect  (left, top, right, bottom, active)
  ;;   10368..10431: char[64] sc_label_utf8
  ;;   10432..10495: StyledText sc_label_st (14px #2bffa3)
  ;;   10496..11135: UiControl sc_ctrl (640B)
  (func $f_world_draw_chat_super_craft_pill (type $t46) (param $ctx i32) (param $x_after f32) (param $pill_h f32) (param $max_row_w f32)
    (local $bridge i32) (local $ctrl i32) (local $st i32) (local $frame i32) (local $gen i32)
    (local $ctx_alpha f64) (local $now f64) (local $alpha f64) (local $cur f64) (local $target f64)
    (local $anim f32) (local $inner f32) (local $half f32) (local $text_w f32) (local $pill_w f32)
    (local $pill_x f32) (local $pill_y f32)
    (local $saved0 i64) (local $saved8 i64) (local $saved16 i64)
    (local $m_a f32) (local $m_d f32) (local $m_e f32) (local $m_f f32)
    local.get $ctx
    f64.load offset=168
    local.tee $ctx_alpha
    f64.const 0.01
    f64.le
    if $invisible
      return
    end
    call $f_world_ui_bridge_ptr
    local.set $bridge
    local.get $bridge
    i32.const 1
    i32.store8 offset=10241
    ;; Rebuild Super Craft StyledText when JS updates sc_label_gen (+10248)
    local.get $bridge
    i32.load offset=10248
    local.tee $gen
    local.get $bridge
    i32.load offset=10252
    i32.ne
    if $rebuild_label
      local.get $bridge
      local.get $gen
      i32.store offset=10252
      local.get $bridge
      i32.const 10432
      i32.add
      local.get $bridge
      i32.const 10368
      i32.add
      i32.const 10747691
      f32.const 14.0
      call $f_world_ui_set_styled_text
    end
    local.get $bridge
    i32.const 10496
    i32.add
    local.set $ctrl
    local.get $bridge
    i32.const 10432
    i32.add
    local.set $st
    ;; Handle native checkbox click when chat bar is visible
    block $no_click
      local.get $ctx_alpha
      f64.const 0.1
      f64.le
      br_if $no_click
      local.get $ctrl
      i32.load offset=448
      i32.const 5438104
      i32.load
      i32.ne
      br_if $no_click
      local.get $ctrl
      i32.load8_u offset=440
      local.get $ctrl
      i32.load offset=512
      i32.or
      i32.eqz
      br_if $no_click
      local.get $bridge
      local.get $bridge
      i32.load8_u offset=10240
      i32.const 1
      i32.xor
      i32.store8 offset=10240
      local.get $bridge
      local.get $bridge
      i32.load offset=10244
      i32.const 1
      i32.add
      i32.store offset=10244
    end
    ;; Smooth checkbox fill animation matching native channel pills (-0.0306495 * dt_ms)
    call $f0375_readClock
    local.set $now
    local.get $bridge
    i32.load8_u offset=10272
    if $has_anim_clock
      local.get $now
      local.get $bridge
      f64.load offset=10264
      f64.sub
      f64.const 0.0
      f64.max
      f64.const -0.0306495
      f64.mul
      call $f0392_expm1
      f64.neg
      f64.const 1.0
      f64.min
      local.set $alpha
    else
      local.get $bridge
      i32.const 1
      i32.store8 offset=10272
      f64.const 1.0
      local.set $alpha
    end
    local.get $bridge
    local.get $now
    f64.store offset=10264
    f64.const 1.0
    f64.const 0.0
    local.get $bridge
    i32.load8_u offset=10240
    select
    local.set $target
    local.get $bridge
    f32.load offset=10256
    f64.promote_f32
    local.tee $cur
    local.get $target
    local.get $cur
    f64.sub
    local.get $alpha
    f64.mul
    f64.add
    f32.demote_f64
    local.tee $anim
    local.set $anim
    local.get $bridge
    local.get $anim
    f32.store offset=10256
    ;; Measure label width + 14px stroke padding (6.0), compute pill width & optional narrow-screen wrap
    local.get $st
    call $f0389_measureTextWidthCached
    f32.const 6.0
    f32.add
    local.set $text_w
    f32.const 28.0
    local.get $text_w
    f32.add
    local.set $pill_w
    local.get $x_after
    f32.const 5.0
    f32.add
    local.set $pill_x
    f32.const 0.0
    local.set $pill_y
    local.get $max_row_w
    f32.const 40.0
    f32.gt
    if $check_wrap
      local.get $pill_x
      local.get $pill_w
      f32.add
      local.get $max_row_w
      f32.const 4.0
      f32.sub
      f32.gt
      if $do_wrap
        f32.const 0.0
        local.set $pill_x
        local.get $pill_h
        f32.const 5.0
        f32.add
        f32.neg
        local.set $pill_y
      end
    end
    ;; Save canvas transform and allocate scratch frame
    local.get $ctx
    i64.load offset=0
    local.set $saved0
    local.get $ctx
    i64.load offset=8
    local.set $saved8
    local.get $ctx
    i64.load offset=16
    local.set $saved16
    global.get $g0
    i32.const 512
    i32.sub
    local.tee $frame
    global.set $g0
    ;; Stack RGB colors: [464]=#666666, [468]=#333333, [472]=#dddddd, [476]=#000000
    local.get $frame
    i32.const 6710886
    i32.store offset=464
    local.get $frame
    i32.const 3355443
    i32.store offset=468
    local.get $frame
    i32.const 14540253
    i32.store offset=472
    local.get $frame
    i32.const 0
    i32.store offset=476
    ;; Translate to pill top-left (pill_x, pill_y)
    local.get $ctx
    local.get $pill_x
    local.get $pill_y
    call $f_world_ui_translate_ctx
    ;; Record screen-space pill bounds in bridge + 10280
    local.get $ctx
    f32.load offset=0
    local.set $m_a
    local.get $ctx
    f32.load offset=12
    local.set $m_d
    local.get $ctx
    f32.load offset=16
    local.set $m_e
    local.get $ctx
    f32.load offset=20
    local.set $m_f
    local.get $bridge
    local.get $m_e
    f32.store offset=10280
    local.get $bridge
    local.get $m_f
    f32.store offset=10284
    local.get $bridge
    local.get $m_e
    local.get $pill_w
    local.get $m_a
    f32.mul
    f32.add
    f32.store offset=10288
    local.get $bridge
    local.get $m_f
    local.get $pill_h
    local.get $m_d
    f32.mul
    f32.add
    f32.store offset=10292
    local.get $bridge
    f32.const 1.0
    f32.store offset=10296
    ;; Draw translucent dark pill background matching native Local/Squad/Guild/Whisper (alpha 76/255, r=3)
    local.get $ctx
    local.get $ctx_alpha
    f64.const 0.2980392156862745
    f64.mul
    local.tee $alpha
    f64.store offset=168
    local.get $ctx
    i32.load offset=228
    local.get $alpha
    f32.demote_f64
    call $f0390_canvas_setGlobalAlpha
    local.get $ctx
    local.get $frame
    i32.const 476
    i32.add
    call $f0374_applyFillColor
    local.get $ctx
    i32.load offset=228
    call $f0376_canvas_beginPath
    local.get $ctx
    call $f0368_syncCanvasTransform
    local.get $ctx
    i32.load offset=228
    f32.const 0.0
    f32.const 0.0
    local.get $pill_w
    local.get $pill_h
    f32.const 3.0
    f32.const 3.0
    f32.const 3.0
    f32.const 3.0
    call $f0548_canvas_roundRect
    local.get $ctx
    i32.load offset=228
    call $f0391_canvas_fill
    ;; Restore globalAlpha
    local.get $ctx
    local.get $ctx_alpha
    f64.store offset=168
    local.get $ctx
    i32.load offset=228
    local.get $ctx_alpha
    f32.demote_f64
    call $f0390_canvas_setGlobalAlpha
    ;; Draw native 25x25 checkbox scaled by 4/7 (0.571429) centered at (12.0, pill_h * 0.5)
    local.get $ctx
    f32.const 12.0
    local.get $pill_h
    f32.const 0.5
    f32.mul
    call $f_world_ui_translate_ctx
    local.get $ctx
    local.get $ctx
    f32.load offset=0
    f32.const 0x1.24924ap-1 (;=0.571429;)
    f32.mul
    f32.store offset=0
    local.get $ctx
    local.get $ctx
    f32.load offset=4
    f32.const 0x1.24924ap-1 (;=0.571429;)
    f32.mul
    f32.store offset=4
    local.get $ctx
    local.get $ctx
    f32.load offset=8
    f32.const 0x1.24924ap-1 (;=0.571429;)
    f32.mul
    f32.store offset=8
    local.get $ctx
    local.get $ctx
    f32.load offset=12
    f32.const 0x1.24924ap-1 (;=0.571429;)
    f32.mul
    f32.store offset=12
    local.get $ctx
    i32.const 1
    i32.store8 offset=48
    local.get $ctx
    f32.const 4.0
    f32.store offset=60
    local.get $ctx
    i32.load offset=228
    f32.const 4.0
    call $f0411_canvas_setLineWidth
    local.get $ctx
    i32.load8_u offset=56
    i32.const 1
    i32.ne
    if $sc_set_join
      local.get $ctx
      i32.const 1
      i32.store8 offset=56
      local.get $ctx
      i32.load offset=228
      i32.const 1
      call $f0428_canvas_setLineJoin
    end
    local.get $ctx
    i32.load offset=228
    call $f0376_canvas_beginPath
    local.get $ctx
    call $f0368_syncCanvasTransform
    local.get $ctx
    i32.load offset=228
    f32.const -12.5
    f32.const -12.5
    f32.const 25.0
    f32.const 25.0
    call $f0449_canvas_rect
    local.get $ctx
    local.get $frame
    i32.const 464
    i32.add
    call $f0374_applyFillColor
    local.get $ctx
    local.get $frame
    i32.const 468
    i32.add
    call $f0407_applyStrokeColor
    local.get $ctx
    i32.load offset=228
    call $f0391_canvas_fill
    local.get $ctx
    call $f0368_syncCanvasTransform
    local.get $ctx
    i32.load offset=228
    call $f0414_canvas_stroke
    local.get $anim
    f32.const 0.005
    f32.gt
    if $sc_draw_inner
      local.get $anim
      f32.const 20.0
      f32.mul
      local.tee $inner
      f32.const -0.5
      f32.mul
      local.set $half
      local.get $ctx
      i32.load offset=228
      call $f0376_canvas_beginPath
      local.get $ctx
      call $f0368_syncCanvasTransform
      local.get $ctx
      i32.load offset=228
      local.get $half
      local.get $half
      local.get $inner
      local.get $inner
      call $f0449_canvas_rect
      local.get $ctx
      local.get $frame
      i32.const 472
      i32.add
      call $f0374_applyFillColor
      local.get $ctx
      i32.load offset=228
      call $f0391_canvas_fill
    end
    ;; Register native checkbox hit rect (-12.5, -12.5, 25, 25) matching Local/Squad/Guild/Whisper
    local.get $ctx_alpha
    f64.const 0.1
    f64.gt
    if $reg_sc_ctrl
      local.get $ctx
      local.get $ctrl
      local.get $frame
      f32.const -12.5
      f32.const -12.5
      f32.const 25.0
      f32.const 25.0
      call $f_world_ui_register_rect_control
    end
    ;; Record screen-space checkbox bounds in bridge + 10304
    local.get $ctx
    f32.load offset=0
    local.set $m_a
    local.get $ctx
    f32.load offset=12
    local.set $m_d
    local.get $ctx
    f32.load offset=16
    local.set $m_e
    local.get $ctx
    f32.load offset=20
    local.set $m_f
    local.get $bridge
    local.get $m_e
    f32.const 12.5
    local.get $m_a
    f32.mul
    f32.sub
    f32.store offset=10304
    local.get $bridge
    local.get $m_f
    f32.const 12.5
    local.get $m_d
    f32.mul
    f32.sub
    f32.store offset=10308
    local.get $bridge
    local.get $m_e
    f32.const 12.5
    local.get $m_a
    f32.mul
    f32.add
    f32.store offset=10312
    local.get $bridge
    local.get $m_f
    f32.const 12.5
    local.get $m_d
    f32.mul
    f32.add
    f32.store offset=10316
    local.get $bridge
    f32.const 1.0
    f32.store offset=10320
    ;; Restore base transform, translate to label origin inside pill, and draw Super Craft StyledText
    local.get $ctx
    local.get $saved0
    i64.store offset=0
    local.get $ctx
    local.get $saved8
    i64.store offset=8
    local.get $ctx
    local.get $saved16
    i64.store offset=16
    local.get $ctx
    local.get $pill_x
    f32.const 24.0
    f32.add
    local.get $pill_y
    local.get $pill_h
    f32.const 19.6
    f32.sub
    f32.const 0.5
    f32.mul
    f32.add
    call $f_world_ui_translate_ctx
    local.get $st
    local.get $ctx
    call $f0401_drawStyledText
    ;; Restore original canvas transform cleanly
    local.get $ctx
    local.get $saved0
    i64.store offset=0
    local.get $ctx
    local.get $saved8
    i64.store offset=8
    local.get $ctx
    local.get $saved16
    i64.store offset=16
    local.get $ctx
    i32.const 1
    i32.store8 offset=48
    local.get $frame
    i32.const 512
    i32.add
    global.set $g0)
  ;; Squad Join / Merge popup native text bridge (inside $g_world_ui_bridge_ptr):
  ;;   11264: u8  sq_override_active (set to 1 by JS for Join/Merge requests, 0 for normal invites)
  ;;   11276: u8  sq_backup_state (0=clean, 2=overridden & original backed up)
  ;;   11328..11455: char[128] sq_title_utf8
  ;;   11456..11711: char[256] sq_sub_utf8
  ;;   11712..11839: char[128] sq_btn_utf8
  ;;   11840..11967: char[128] sq_orig_title_utf8 (WASM backup)
  ;;   11968..12095: char[128] sq_orig_btn_utf8   (WASM backup)
  ;;   12096..12223: char[128] sq_sender_utf8     (raw sender captured by WASM)
  ;;   12224: u32 sq_sender_len
  ;;   12228: u32 sq_sender_seq (bumped whenever sender changes)
  (func $f_world_squad_popup_set_sender (type $t4) (param $ptr i32) (param $len i32) (result i32)
    (local $bridge i32) (local $clamped i32) (local $same i32)
    call $f_world_ui_bridge_ptr
    local.set $bridge
    local.get $len
    i32.const 126
    local.get $len
    i32.const 126
    i32.lt_u
    select
    local.set $clamped
    i32.const 0
    local.set $same
    local.get $bridge
    i32.load offset=12224
    local.get $clamped
    i32.eq
    if $check_bytes
      local.get $clamped
      i32.eqz
      if $empty_same
        i32.const 1
        local.set $same
      else
        local.get $bridge
        i32.const 12096
        i32.add
        local.get $ptr
        local.get $clamped
        call $f0378_memcmp
        i32.eqz
        local.set $same
      end
    end
    local.get $same
    i32.eqz
    if $sender_changed
      local.get $clamped
      if $has_sender_bytes
        local.get $bridge
        i32.const 12096
        i32.add
        local.get $ptr
        local.get $clamped
        call $f0365_memcpy
        drop
      end
      local.get $bridge
      i32.const 12096
      i32.add
      local.get $clamped
      i32.add
      i32.const 0
      i32.store8
      local.get $bridge
      local.get $clamped
      i32.store offset=12224
      ;; Clear stale override when a new sender arrives
      local.get $bridge
      i32.const 0
      i32.store8 offset=11264
      local.get $bridge
      local.get $bridge
      i32.load offset=12228
      i32.const 1
      i32.add
      i32.store offset=12228
    end
    local.get $bridge
    i32.load8_u offset=11264)
  (func $f_world_squad_popup_sync (type $t11)
    (local $bridge i32) (local $backup i32)
    call $f_world_ui_bridge_ptr
    local.set $bridge
    local.get $bridge
    i32.load8_u offset=11276
    local.set $backup
    local.get $bridge
    i32.load8_u offset=11264
    if $apply_override
      local.get $backup
      i32.eqz
      if $save_orig
        i32.const 5483624
        local.get $bridge
        i32.const 11840
        i32.add
        i32.const 126
        call $f_world_copy_styled_text_cstr
        ;; 5484336 is a MeasuredStyledText wrapper whose embedded StyledText starts at +4 (5484340).
        i32.const 5484340
        local.get $bridge
        i32.const 11968
        i32.add
        i32.const 126
        call $f_world_copy_styled_text_cstr
      end
      local.get $bridge
      i32.load8_u offset=11328
      if $has_title
        i32.const 5483624
        local.get $bridge
        i32.const 11328
        i32.add
        call $f_world_assign_styled_text_cstr
      end
      local.get $bridge
      i32.load8_u offset=11456
      if $has_sub
        i32.const 5482836
        local.get $bridge
        i32.const 11456
        i32.add
        call $f_world_assign_styled_text_cstr
      end
      local.get $bridge
      i32.load8_u offset=11712
      if $has_btn
        i32.const 5484340
        local.get $bridge
        i32.const 11712
        i32.add
        call $f_world_assign_styled_text_cstr
      end
      local.get $bridge
      i32.const 2
      i32.store8 offset=11276
    else
      local.get $backup
      i32.const 2
      i32.eq
      if $restore_orig
        local.get $bridge
        i32.load8_u offset=11840
        if $rest_title
          i32.const 5483624
          local.get $bridge
          i32.const 11840
          i32.add
          call $f_world_assign_styled_text_cstr
        end
        local.get $bridge
        i32.load8_u offset=11968
        if $rest_btn
          i32.const 5484340
          local.get $bridge
          i32.const 11968
          i32.add
          call $f_world_assign_styled_text_cstr
        end
        local.get $bridge
        i32.const 0
        i32.store8 offset=11276
      end
    end)
  ;; Native Guild Officer & Members (N/200) bridge (total 135168 bytes):
  ;;   0..3:     u32 magic = 0x57474C44 ('WGLD')
  ;;   4..7:     u32 version = 1
  ;;   8:        u8  loaded (1 when guild-ui state is populated)
  ;;   9:        u8  viewer_is_leader
  ;;   10:       u8  officer_count
  ;;   11:       u8  max_officers (default 10)
  ;;   12..15:   u32 click_seq (bumped by WASM on native Officer button click)
  ;;   16..19:   i32 clicked_slot (0..199)
  ;;   20:       u8  clicked_promote (1=promote, 0=demote)
  ;;   24..27:   u32 strings_gen (bumped by JS on localized string update)
  ;;   28..31:   u32 strings_synced_gen
  ;;   32..35:   u32 last_guild_ptr (live active guild struct ptr written by WASM)
  ;;   36..39:   u32 panel_seen_frame (i32[5438104] written by WASM while Guild panel draws)
  ;;   40..43:   u32 guild_member_count (i32[6223616] written by WASM)
  ;;   256..319: char[64]  officer_badge_utf8  (e.g. "(Officer)")
  ;;   320..383: char[64]  officer_btn_utf8    (e.g. "Officer")
  ;;   384..511: char[128] members_header_utf8 (e.g. "Members (150/200)")
  ;;   512..711: u8[200]   slot_role (0=none, 1=leader, 2=officer badge, 3=officer btn gold, 4=member btn teal/gray)
  ;;   768..831: StyledText officer_badge_st   (14px white)
  ;;   832..895: StyledText officer_btn_on_st  (12px white)
  ;;   896..959: StyledText officer_btn_off_st (12px #d8d8d8)
  ;;   1024..129023:   200 x 640-byte native UiControl instances
  ;;   129024..133023: 200 x 20-byte button screen bounds (f32 l,t,r,b + i32 seen_frame)
  (func $f_world_guild_bridge_ptr (type $t8) (result i32)
    (local $ptr i32) (local $i i32)
    global.get $g_world_guild_bridge_ptr
    local.tee $ptr
    if $ready
      local.get $ptr
      return
    end
    i32.const 135168
    call $f0369_malloc
    local.tee $ptr
    i32.const 0
    i32.const 135168
    call $f0396_memset
    drop
    local.get $ptr
    i32.const 1464290372
    i32.store offset=0
    local.get $ptr
    i32.const 1
    i32.store offset=4
    local.get $ptr
    i32.const 10
    i32.store8 offset=11
    ;; Initialize 200 native UiControl instances for Officer toggle buttons
    i32.const 0
    local.set $i
    loop $init_gctrls
      local.get $ptr
      i32.const 1024
      i32.add
      local.get $i
      i32.const 640
      i32.mul
      i32.add
      call $f_world_ui_init_control
      local.get $i
      i32.const 1
      i32.add
      local.tee $i
      i32.const 200
      i32.lt_u
      br_if $init_gctrls
    end
    ;; Default "(Officer)" (+256) and "Officer" (+320)
    local.get $ptr
    i32.const 1717980968
    i32.store offset=256
    local.get $ptr
    i32.const 1919247209
    i32.store offset=260
    local.get $ptr
    i32.const 41
    i32.store16 offset=264
    local.get $ptr
    i32.const 1768318543
    i32.store offset=320
    local.get $ptr
    i32.const 7497059
    i32.store offset=324
    local.get $ptr
    i32.const 768
    i32.add
    local.get $ptr
    i32.const 256
    i32.add
    i32.const 16777215
    f32.const 14.0
    call $f_world_ui_set_styled_text
    local.get $ptr
    i32.const 832
    i32.add
    local.get $ptr
    i32.const 320
    i32.add
    i32.const 16777215
    f32.const 12.0
    call $f_world_ui_set_styled_text
    local.get $ptr
    i32.const 896
    i32.add
    local.get $ptr
    i32.const 320
    i32.add
    i32.const 14211288
    f32.const 12.0
    call $f_world_ui_set_styled_text
    local.get $ptr
    global.set $g_world_guild_bridge_ptr
    local.get $ptr)
  (func $f_world_guild_sync_strings (type $t1) (param $bridge i32)
    (local $gen i32)
    local.get $bridge
    i32.load offset=24
    local.tee $gen
    local.get $bridge
    i32.load offset=28
    i32.eq
    if $up_to_date
      return
    end
    local.get $bridge
    local.get $gen
    i32.store offset=28
    local.get $bridge
    i32.const 768
    i32.add
    local.get $bridge
    i32.const 256
    i32.add
    i32.const 16777215
    f32.const 14.0
    call $f_world_ui_set_styled_text
    local.get $bridge
    i32.const 832
    i32.add
    local.get $bridge
    i32.const 320
    i32.add
    i32.const 16777215
    f32.const 12.0
    call $f_world_ui_set_styled_text
    local.get $bridge
    i32.const 896
    i32.add
    local.get $bridge
    i32.const 320
    i32.add
    i32.const 14211288
    f32.const 12.0
    call $f_world_ui_set_styled_text)
  (func $f_world_guild_apply_members_header (type $t2) (param $guild_ptr i32) (result i32)
    (local $bridge i32)
    call $f_world_guild_bridge_ptr
    local.set $bridge
    local.get $bridge
    local.get $guild_ptr
    i32.store offset=32
    local.get $bridge
    i32.const 5438104
    i32.load
    i32.store offset=36
    local.get $bridge
    i32.const 6223616
    i32.load
    i32.store offset=40
    local.get $bridge
    i32.load8_u offset=8
    if $loaded
      local.get $bridge
      i32.load8_u offset=384
      if $has_header
        i32.const 5990684
        local.get $bridge
        i32.const 384
        i32.add
        call $f_world_assign_styled_text_cstr
        i32.const 1
        return
      end
    end
    i32.const 0)
  (func $f_world_draw_guild_role_col (type $t3) (param $ctx i32) (param $row i32) (param $col_entry i32)
    (local $guild_mgr i32) (local $guild i32) (local $bridge i32) (local $frame_id i32)
    (local $slot i32) (local $role i32) (local $can_toggle i32) (local $ctrl i32) (local $st i32)
    (local $frame i32) (local $bptr i32)
    (local $col_w f32) (local $col_h f32) (local $text_w f32) (local $btn_w f32)
    (local $btn_x f32) (local $btn_y f32)
    (local $saved0 i64) (local $saved8 i64) (local $saved16 i64)
    (local $m_a f32) (local $m_d f32) (local $m_e f32) (local $m_f f32)
    i32.const 5440332
    i32.load8_u
    i32.eqz
    if $no_world
      return
    end
    i32.const 5440336
    local.tee $guild_mgr
    i32.load offset=1036
    i32.eqz
    if $no_guild_cnt
      return
    end
    local.get $guild_mgr
    i32.load offset=1044
    i32.load
    local.tee $guild
    i32.eqz
    if $no_guild_ptr
      return
    end
    local.get $row
    i32.load offset=152
    local.tee $slot
    i32.const 200
    i32.ge_u
    if $bad_slot
      return
    end
    call $f_world_guild_bridge_ptr
    local.set $bridge
    i32.const 5438104
    i32.load
    local.set $frame_id
    local.get $bridge
    local.get $guild
    i32.store offset=32
    local.get $bridge
    local.get $frame_id
    i32.store offset=36
    ;; Determine member role: prefer authoritative guild-ui bridge once loaded, fallback to WS leader bit
    local.get $bridge
    i32.load8_u offset=8
    if $use_bridge
      local.get $bridge
      i32.const 512
      i32.add
      local.get $slot
      i32.add
      i32.load8_u
      local.set $role
    else
      local.get $guild
      local.get $slot
      i32.const 1
      call $f_world_guild_slot_base
      i32.const 2444
      i32.add
      i32.load8_u
      i32.const 2
      i32.and
      i32.const 0
      i32.ne
      local.set $role
    end
    local.get $role
    i32.eqz
    if $role_empty
      return
    end
    ;; Save canvas transform
    local.get $ctx
    i64.load offset=0
    local.set $saved0
    local.get $ctx
    i64.load offset=8
    local.set $saved8
    local.get $ctx
    i64.load offset=16
    local.set $saved16
    ;; role 1: actual Leader -> native (Leader) StyledText
    local.get $role
    i32.const 1
    i32.eq
    if $draw_leader
      local.get $row
      i32.const 160
      i32.add
      local.get $ctx
      call $f0401_drawStyledText
      local.get $ctx
      local.get $saved0
      i64.store offset=0
      local.get $ctx
      local.get $saved8
      i64.store offset=8
      local.get $ctx
      local.get $saved16
      i64.store offset=16
      local.get $ctx
      i32.const 1
      i32.store8 offset=48
      return
    end
    local.get $bridge
    call $f_world_guild_sync_strings
    local.get $col_entry
    f32.load offset=40
    local.set $col_w
    local.get $col_entry
    f32.load offset=44
    local.set $col_h
    ;; role 2: Officer badge for non-leader viewer (or sub-guild officer)
    local.get $role
    i32.const 2
    i32.eq
    if $draw_officer_badge
      local.get $bridge
      i32.const 768
      i32.add
      local.tee $st
      call $f0389_measureTextWidthCached
      f32.const 6.0
      f32.add
      local.set $text_w
      local.get $ctx
      local.get $col_w
      local.get $text_w
      f32.sub
      f32.const 0.5
      f32.mul
      f32.const 0.0
      call $f_world_ui_translate_ctx
      local.get $st
      local.get $ctx
      call $f0401_drawStyledText
      local.get $ctx
      local.get $saved0
      i64.store offset=0
      local.get $ctx
      local.get $saved8
      i64.store offset=8
      local.get $ctx
      local.get $saved16
      i64.store offset=16
      local.get $ctx
      i32.const 1
      i32.store8 offset=48
      return
    end
    ;; role 3 (Officer, gold) or role 4 (regular member, teal/gray) -> native Officer toggle button
    local.get $role
    i32.const 3
    i32.eq
    local.get $bridge
    i32.load8_u offset=10
    local.get $bridge
    i32.load8_u offset=11
    i32.lt_u
    i32.or
    local.set $can_toggle
    local.get $bridge
    i32.const 1024
    i32.add
    local.get $slot
    i32.const 640
    i32.mul
    i32.add
    local.set $ctrl
    ;; Handle native left-click / tap event from previous frame
    local.get $can_toggle
    if $check_btn_click
      local.get $ctrl
      i32.load offset=448
      local.get $frame_id
      i32.eq
      if $btn_cur_frame
        local.get $ctrl
        i32.load8_u offset=440
        local.get $ctrl
        i32.load offset=512
        i32.or
        if $btn_clicked
          local.get $bridge
          local.get $slot
          i32.store offset=16
          local.get $bridge
          local.get $role
          i32.const 4
          i32.eq
          i32.store8 offset=20
          local.get $bridge
          local.get $bridge
          i32.load offset=12
          i32.const 1
          i32.add
          i32.store offset=12
        end
      end
    end
    ;; Select StyledText & measure exact 12px text width (trunc(12*0.12*2)<<1 = 4.0)
    local.get $bridge
    i32.const 832
    i32.add
    local.get $bridge
    i32.const 896
    i32.add
    local.get $can_toggle
    select
    local.tee $st
    call $f0389_measureTextWidthCached
    f32.const 4.0
    f32.add
    local.tee $text_w
    f32.const 14.0
    f32.add
    f32.const 56.0
    f32.max
    local.set $btn_w
    local.get $col_w
    local.get $btn_w
    f32.sub
    f32.const 0.5
    f32.mul
    local.set $btn_x
    local.get $col_h
    f32.const 20.0
    f32.sub
    f32.const 0.5
    f32.mul
    local.set $btn_y
    global.get $g0
    i32.const 16
    i32.sub
    local.tee $frame
    global.set $g0
    ;; RGB: gold #e3b536 (3585507), teal #5d979c (10262365), gray #777777 (7829367)
    local.get $role
    i32.const 3
    i32.eq
    if $rgb_gold
      local.get $frame
      i32.const 3585507
      i32.store offset=0
    else
      local.get $can_toggle
      if $rgb_teal
        local.get $frame
        i32.const 10262365
        i32.store offset=0
      else
        local.get $frame
        i32.const 7829367
        i32.store offset=0
      end
    end
    ;; Draw native rounded button (same border=4, radius=4, height=20 as native Kick)
    local.get $ctx
    local.get $ctrl
    i32.const 0
    local.get $can_toggle
    select
    local.get $frame
    f32.const 4.0
    f32.const 4.0
    local.get $btn_x
    local.get $btn_y
    local.get $btn_w
    f32.const 20.0
    local.get $can_toggle
    i32.const 0
    call $f0470_drawRoundedControl
    ;; Record screen-space bounds in bridge + 129024 + slot * 20
    local.get $ctx
    f32.load offset=0
    local.set $m_a
    local.get $ctx
    f32.load offset=12
    local.set $m_d
    local.get $ctx
    f32.load offset=16
    local.set $m_e
    local.get $ctx
    f32.load offset=20
    local.set $m_f
    local.get $bridge
    i32.const 129024
    i32.add
    local.get $slot
    i32.const 20
    i32.mul
    i32.add
    local.tee $bptr
    local.get $m_e
    local.get $btn_x
    local.get $m_a
    f32.mul
    f32.add
    f32.store offset=0
    local.get $bptr
    local.get $m_f
    local.get $btn_y
    local.get $m_d
    f32.mul
    f32.add
    f32.store offset=4
    local.get $bptr
    local.get $m_e
    local.get $btn_x
    local.get $btn_w
    f32.add
    local.get $m_a
    f32.mul
    f32.add
    f32.store offset=8
    local.get $bptr
    local.get $m_f
    local.get $btn_y
    f32.const 20.0
    f32.add
    local.get $m_d
    f32.mul
    f32.add
    f32.store offset=12
    local.get $bptr
    local.get $frame_id
    i32.store offset=16
    ;; Center 12px Officer label inside button
    local.get $ctx
    local.get $saved0
    i64.store offset=0
    local.get $ctx
    local.get $saved8
    i64.store offset=8
    local.get $ctx
    local.get $saved16
    i64.store offset=16
    local.get $ctx
    local.get $btn_x
    local.get $btn_w
    local.get $text_w
    f32.sub
    f32.const 0.5
    f32.mul
    f32.add
    local.get $btn_y
    f32.const 1.6
    f32.add
    call $f_world_ui_translate_ctx
    local.get $st
    local.get $ctx
    call $f0401_drawStyledText
    ;; Restore transform & stack frame
    local.get $ctx
    local.get $saved0
    i64.store offset=0
    local.get $ctx
    local.get $saved8
    i64.store offset=8
    local.get $ctx
    local.get $saved16
    i64.store offset=16
    local.get $ctx
    i32.const 1
    i32.store8 offset=48
    local.get $frame
    i32.const 16
    i32.add
    global.set $g0)
  ;; ============================================================================
  ;; Native WASM Migrations (zero JS heap patching in web/local.js):
  ;;   1. $f_world_patch_corruption_descriptions (called at start of Of/ctors)
  ;;   2. $f_world_sync_guild_slash_commands     (called per-frame, O(1) fast path)
  ;;   3. $f_world_sync_passive_mimics           (called per-frame via $f_world_per_frame_sync)
  ;;   4. $f_world_draw_split_teammate_minimap_dots (called natively inside f2242)
  ;; Static read-only string/descriptor segment lives at 11824608 (16 KiB).
  ;; ============================================================================
  (func $f_world_patch_corruption_descriptions (type $t11)
    (local $key_ptr i32) (local $key_len i32) (local $tab i32) (local $cnt i32)
    (local $idx i32) (local $desc i32) (local $entry i32) (local $cptr i32) (local $clen i32)
    (local $pos i32) (local $limit i32) (local $vstart i32) (local $vend i32)
    (local $rptr i32) (local $rlen i32) (local $new_len i32) (local $new_ptr i32) (local $ch i32)
    i32.const 11824608
    i32.load offset=0
    local.set $key_ptr
    i32.const 11824608
    i32.load offset=4
    local.set $key_len
    i32.const 11824608
    i32.load offset=8
    local.set $tab
    i32.const 11824608
    i32.load offset=12
    local.set $cnt
    i32.const 0
    local.set $idx
    block $all_done
      loop $next_lang
        local.get $idx
        local.get $cnt
        i32.ge_u
        br_if $all_done
        local.get $tab
        local.get $idx
        i32.const 12
        i32.mul
        i32.add
        local.tee $desc
        i32.load offset=0
        i32.const 16
        i32.mul
        i32.const 4418320
        i32.add
        local.tee $entry
        i32.load offset=8
        local.set $cptr
        local.get $entry
        i32.load offset=12
        local.set $clen
        block $skip_entry
          local.get $cptr
          i32.eqz
          br_if $skip_entry
          local.get $clen
          local.get $key_len
          i32.le_u
          br_if $skip_entry
          local.get $clen
          local.get $key_len
          i32.sub
          local.set $limit
          i32.const 0
          local.set $pos
          block $found_key
            loop $scan_key
              local.get $pos
              local.get $limit
              i32.gt_u
              br_if $skip_entry
              ;; Fast first-byte check ('P' == 80) before memcmp
              local.get $cptr
              local.get $pos
              i32.add
              i32.load8_u
              i32.const 80
              i32.eq
              if $first_match
                local.get $cptr
                local.get $pos
                i32.add
                local.get $key_ptr
                local.get $key_len
                call $f0378_memcmp
                i32.eqz
                br_if $found_key
              end
              local.get $pos
              i32.const 1
              i32.add
              local.set $pos
              br $scan_key
            end
          end
          local.get $pos
          local.get $key_len
          i32.add
          local.tee $vstart
          local.set $vend
          block $found_eol
            loop $scan_eol
              local.get $vend
              local.get $clen
              i32.ge_u
              br_if $found_eol
              local.get $cptr
              local.get $vend
              i32.add
              i32.load8_u
              local.tee $ch
              i32.const 10
              i32.eq
              local.get $ch
              i32.const 13
              i32.eq
              i32.or
              br_if $found_eol
              local.get $vend
              i32.const 1
              i32.add
              local.set $vend
              br $scan_eol
            end
          end
          local.get $desc
          i32.load offset=4
          local.set $rptr
          local.get $desc
          i32.load offset=8
          local.set $rlen
          local.get $clen
          local.get $vend
          local.get $vstart
          i32.sub
          i32.sub
          local.get $rlen
          i32.add
          local.tee $new_len
          call $f0369_malloc
          local.tee $new_ptr
          i32.eqz
          br_if $skip_entry
          local.get $new_ptr
          local.get $cptr
          local.get $vstart
          call $f0365_memcpy
          drop
          local.get $new_ptr
          local.get $vstart
          i32.add
          local.get $rptr
          local.get $rlen
          call $f0365_memcpy
          drop
          local.get $clen
          local.get $vend
          i32.gt_u
          if $copy_tail
            local.get $new_ptr
            local.get $vstart
            i32.add
            local.get $rlen
            i32.add
            local.get $cptr
            local.get $vend
            i32.add
            local.get $clen
            local.get $vend
            i32.sub
            call $f0365_memcpy
            drop
          end
          local.get $entry
          local.get $new_ptr
          i32.store offset=8
          local.get $entry
          local.get $new_len
          i32.store offset=12
        end
        local.get $idx
        i32.const 1
        i32.add
        local.set $idx
        br $next_lang
      end
    end)
  (func $f_world_sync_guild_slash_commands (type $t11)
    (local $locale i32) (local $lptr i32) (local $llen i32) (local $flag i32)
    (local $tab i32) (local $cnt i32) (local $idx i32) (local $desc i32)
    (local $entry i32) (local $tptr i32) (local $tlen i32) (local $j i32) (local $ilen i32)
    ;; Require native Table-2 command array at 5311984 to be initialized
    i32.const 5312056
    i32.load
    i32.const 40
    i32.ne
    if $not_ready_id
      return
    end
    i32.const 5311984
    i32.load
    i32.eqz
    if $not_ready_ptr
      return
    end
    ;; Detect client locale (1 = zh*, 0 = en/other) from native SSO string at 5989556/5989568
    i32.const 0
    local.set $locale
    i32.const 5989568
    i32.load8_u
    if $lang_ready
      i32.const 5989567
      i32.load8_s
      local.tee $flag
      i32.const 0
      i32.lt_s
      if $long_lang
        i32.const 5989556
        i32.load
        local.set $lptr
        i32.const 5989560
        i32.load
        local.set $llen
      else
        i32.const 5989556
        local.set $lptr
        local.get $flag
        local.set $llen
      end
      local.get $llen
      i32.const 2
      i32.ge_u
      local.get $lptr
      i32.const 0
      i32.ne
      i32.and
      if $chk_zh
        local.get $lptr
        i32.load8_u offset=0
        i32.const 32
        i32.or
        i32.const 122
        i32.eq
        local.get $lptr
        i32.load8_u offset=1
        i32.const 32
        i32.or
        i32.const 104
        i32.eq
        i32.and
        if $is_zh
          i32.const 1
          local.set $locale
        end
      end
    end
    local.get $locale
    global.get $g_world_slash_locale
    i32.eq
    if $unchanged
      return
    end
    i32.const 11824608
    i32.load offset=16
    local.set $tab
    i32.const 11824608
    i32.load offset=20
    local.set $cnt
    i32.const 0
    local.set $idx
    block $slash_done
      loop $slash_loop
        local.get $idx
        local.get $cnt
        i32.ge_u
        br_if $slash_done
        local.get $tab
        local.get $idx
        i32.const 36
        i32.mul
        i32.add
        local.tee $desc
        i32.load offset=0
        i32.const 80
        i32.mul
        i32.const 5311984
        i32.add
        local.set $entry
        ;; +0 name_ptr, +4 name_len, +8 admin_only=0, +16 width_valid=0
        local.get $entry
        local.get $desc
        i32.load offset=4
        i32.store offset=0
        local.get $entry
        local.get $desc
        i32.load offset=8
        i32.store offset=4
        local.get $entry
        i32.const 0
        i32.store8 offset=8
        local.get $entry
        i32.const 0
        i32.store8 offset=16
        ;; +32 display_text (libc++ std::string assigned cleanly via $f0415_assignStringBytes)
        local.get $locale
        if $pick_zh
          local.get $desc
          i32.load offset=20
          local.set $tptr
          local.get $desc
          i32.load offset=24
          local.set $tlen
        else
          local.get $desc
          i32.load offset=12
          local.set $tptr
          local.get $desc
          i32.load offset=16
          local.set $tlen
        end
        local.get $entry
        i32.const 32
        i32.add
        local.get $tptr
        local.get $tlen
        call $f0415_assignStringBytes
        ;; +60..+71 initials SSO std::string
        local.get $desc
        i32.load8_u offset=35
        local.set $ilen
        i32.const 0
        local.set $j
        loop $init_copy
          local.get $entry
          i32.const 60
          i32.add
          local.get $j
          i32.add
          local.get $j
          local.get $ilen
          i32.lt_u
          if $r1 (result i32)
            local.get $desc
            i32.const 28
            i32.add
            local.get $j
            i32.add
            i32.load8_u
          else
            i32.const 0
          end
          i32.store8
          local.get $j
          i32.const 1
          i32.add
          local.tee $j
          i32.const 11
          i32.lt_u
          br_if $init_copy
        end
        local.get $entry
        local.get $ilen
        i32.store8 offset=71
        local.get $idx
        i32.const 1
        i32.add
        local.set $idx
        br $slash_loop
      end
    end
    local.get $locale
    global.set $g_world_slash_locale)
  (func $f_world_sync_passive_mimics (type $t11)
    (local $view i32) (local $entity i32) (local $player i32)
    (local $extra i32) (local $row_size i32) (local $equip i32)
    (local $cnt i32) (local $widget i32) (local $idx i32)
    (local $slot i32) (local $prev_slot i32) (local $src i32)
    i32.const 5440332
    i32.load8_u
    i32.eqz
    if $inactive
      return
    end
    i32.const 5440920
    i32.load
    i32.eqz
    if $no_views
      return
    end
    i32.const 5440928
    i32.load
    local.tee $view
    i32.eqz
    if $no_view_list
      return
    end
    local.get $view
    i32.load
    local.tee $view
    i32.eqz
    if $no_view
      return
    end
    local.get $view
    i32.load offset=12
    local.tee $entity
    i32.eqz
    if $no_ent
      return
    end
    local.get $entity
    i32.load offset=68
    local.tee $player
    i32.eqz
    if $no_player
      return
    end
    ;; Highest unlocked extra slot in talent bits 7..11
    local.get $player
    i32.load8_u offset=33
    i32.const 7
    i32.shr_u
    local.get $player
    i32.load8_u offset=34
    i32.const 15
    i32.and
    i32.const 1
    i32.shl
    i32.or
    local.set $extra
    i32.const 37
    local.get $extra
    i32.clz
    i32.sub
    local.set $row_size
    local.get $player
    i32.const 52
    i32.add
    local.set $equip
    i32.const 5189044
    i32.load
    local.tee $cnt
    i32.eqz
    if $no_widgets
      return
    end
    i32.const 5189052
    i32.load
    local.tee $widget
    i32.eqz
    if $null_widgets
      return
    end
    i32.const 0
    local.set $idx
    block $mimic_done
      loop $mimic_loop
        local.get $idx
        local.get $cnt
        i32.ge_u
        br_if $mimic_done
        local.get $widget
        i32.load8_u
        i32.const 93
        i32.eq
        if $is_mimic
          local.get $widget
          local.get $widget
          i32.load8_u offset=376
          i32.const 6
          i32.eq
          if $r2 (result i32)
            i32.const 328
          else
            i32.const 4
          end
          i32.add
          i32.load
          local.tee $slot
          local.get $row_size
          i32.lt_u
          if $in_row
            local.get $equip
            local.get $slot
            i32.const 1
            i32.shl
            i32.add
            i32.load8_u
            i32.const 93
            i32.eq
            if $slot_is_mimic
              local.get $slot
              i32.eqz
              if $r3 (result i32)
                local.get $row_size
                i32.const 1
                i32.sub
              else
                local.get $slot
                i32.const 1
                i32.sub
              end
              local.set $prev_slot
              local.get $equip
              local.get $prev_slot
              i32.const 1
              i32.shl
              i32.add
              i32.load8_u
              local.tee $src
              i32.const 0
              i32.ne
              local.get $src
              i32.const 80
              i32.ne
              i32.and
              if $valid_src
                i32.const 5716260
                local.get $src
                i32.const 40
                i32.mul
                i32.add
                i32.load8_u
                if $is_passive
                  local.get $widget
                  f32.const 1.0
                  f32.store offset=304
                end
              end
            end
          end
        end
        local.get $widget
        i32.const 384
        i32.add
        local.set $widget
        local.get $idx
        i32.const 1
        i32.add
        local.set $idx
        br $mimic_loop
      end
    end)
  (func $f_world_per_frame_sync (type $t11)
    ;; Keep Passkey reminder skipped natively even after account reset
    i32.const 4663825
    i32.const 1
    i32.store8
    call $f_world_sync_guild_slash_commands
    call $f_world_sync_passive_mimics)
  ;; ============================================================================
  ;; Native WASM Split-Teammate Minimap Dot Scanner & Renderer (replaces both
  ;; web/catalog.js applySplitTeammateMinimapDots & web/local.js JS scanner).
  ;; Scratch buffer ($g_world_split_mm_ptr, 4096 B):
  ;;   0..7:     f64 last_scan_ms
  ;;   8..11:    u32 dot_count (0..30)
  ;;   12:       u8  has_scanned
  ;;   16..255:  30 x 8B cached dots { u32 handle, u8 is_squad }
  ;;   256..319: self entities { u32 count, u32[12] ents }
  ;;   320..383: native squad entities { u32 count, u32[8] ents }
  ;;   384..1215: native guild entities { u32 count, u32[200] ents }
  ;;   1216..1999: candidates { u32 count, 32 x 24B (ent, skin, is_squad, fb_sso, nptr, nlen) }
  ;;   2048..3075: split players { u32 count, 64 x 16B (ent, skin, nptr, nlen) }
  ;;   3072..3199: f64/u32 temp coords & best-per-skin table
  ;; ============================================================================
  (func $f_world_split_mm_ptr (type $t8) (result i32)
    (local $ptr i32)
    global.get $g_world_split_mm_ptr
    local.tee $ptr
    if $ready
      local.get $ptr
      return
    end
    i32.const 4096
    call $f0369_malloc
    local.tee $ptr
    i32.eqz
    if $oom
      i32.const 0
      return
    end
    local.get $ptr
    i32.const 0
    i32.const 4096
    call $f0396_memset
    drop
    local.get $ptr
    global.set $g_world_split_mm_ptr
    local.get $ptr)
  (func $f_world_split_mm_resolve_handle (type $t2) (param $handle i32) (result i32)
    (local $chunk i32) (local $ent i32)
    local.get $handle
    i32.const 32768
    i32.lt_u
    if $bad_h
      i32.const 0
      return
    end
    i32.const 5441848
    local.get $handle
    i32.const 7
    i32.shr_u
    i32.const 252
    i32.and
    i32.add
    i32.load
    local.tee $chunk
    i32.eqz
    if $no_chunk
      i32.const 0
      return
    end
    local.get $chunk
    local.get $handle
    i32.const 511
    i32.and
    i32.const 408
    i32.mul
    i32.add
    local.tee $ent
    i32.load offset=28
    local.get $handle
    i32.xor
    i32.const 32767
    i32.gt_u
    if $stale_gen
      i32.const 0
      return
    end
    local.get $ent)
  ;; Read libc++ 12B SSO string into out_ptr (+0 ptr, +4 len). Returns len (0 if invalid).
  (func $f_world_split_mm_read_sso (type $t4) (param $sso i32) (param $out i32) (result i32)
    (local $flag i32) (local $sptr i32) (local $slen i32)
    local.get $sso
    i32.eqz
    if $null_sso
      local.get $out
      i32.const 0
      i32.store offset=0
      local.get $out
      i32.const 0
      i32.store offset=4
      i32.const 0
      return
    end
    local.get $sso
    i32.load8_s offset=11
    local.tee $flag
    i32.const 0
    i32.lt_s
    if $is_long
      local.get $sso
      i32.load offset=0
      local.set $sptr
      local.get $sso
      i32.load offset=4
      local.set $slen
    else
      local.get $sso
      local.set $sptr
      local.get $flag
      local.set $slen
    end
    local.get $slen
    i32.eqz
    local.get $slen
    i32.const 128
    i32.gt_u
    i32.or
    local.get $sptr
    i32.eqz
    i32.or
    if $bad_str
      local.get $out
      i32.const 0
      i32.store offset=0
      local.get $out
      i32.const 0
      i32.store offset=4
      i32.const 0
      return
    end
    local.get $out
    local.get $sptr
    i32.store offset=0
    local.get $out
    local.get $slen
    i32.store offset=4
    local.get $slen)
  ;; Strip trailing " (TAG)" sub-guild suffix from (ptr, len), returning stripped length.
  (func $f_world_split_mm_strip_tag_len (type $t4) (param $ptr i32) (param $len i32) (result i32)
    (local $i i32)
    local.get $len
    i32.const 4
    i32.lt_u
    if $too_short
      local.get $len
      return
    end
    local.get $ptr
    local.get $len
    i32.const 1
    i32.sub
    i32.add
    i32.load8_u
    i32.const 41
    i32.ne
    if $not_rparen
      local.get $len
      return
    end
    local.get $len
    i32.const 2
    i32.sub
    local.set $i
    block $scan_done
      loop $scan_back
        local.get $i
        i32.const 1
        i32.lt_s
        br_if $scan_done
        local.get $ptr
        local.get $i
        i32.add
        i32.load8_u
        i32.const 32
        i32.eq
        if $is_space
          local.get $ptr
          local.get $i
          i32.const 1
          i32.add
          i32.add
          i32.load8_u
          i32.const 40
          i32.eq
          if $found_open
            local.get $i
            return
          end
        end
        local.get $i
        i32.const 1
        i32.sub
        local.set $i
        br $scan_back
      end
    end
    local.get $len)
  ;; Read finite world (x, y) into f64[2] at $out. Returns 1 if valid, 0 otherwise.
  (func $f_world_split_mm_read_pos (type $t4) (param $ent i32) (param $out i32) (result i32)
    (local $tx i32) (local $x f64) (local $y f64)
    local.get $ent
    i32.eqz
    if $null_ent
      i32.const 0
      return
    end
    local.get $ent
    i32.load offset=84
    local.tee $tx
    i32.eqz
    if $null_tx
      i32.const 0
      return
    end
    local.get $tx
    i32.load8_u offset=352
    if $use_f64
      local.get $tx
      f64.load offset=360
      local.set $x
      local.get $tx
      f64.load offset=368
      local.set $y
    else
      local.get $tx
      f32.load offset=12
      f64.promote_f32
      local.set $x
      local.get $tx
      f32.load offset=16
      f64.promote_f32
      local.set $y
    end
    local.get $x
    local.get $x
    f64.sub
    f64.const 0.0
    f64.eq
    local.get $y
    local.get $y
    f64.sub
    f64.const 0.0
    f64.eq
    i32.and
    i32.eqz
    if $non_finite
      i32.const 0
      return
    end
    local.get $out
    local.get $x
    f64.store offset=0
    local.get $out
    local.get $y
    f64.store offset=8
    i32.const 1)
  ;; Check if $val appears in u32 array { count @ arr, items @ arr+4 }.
  (func $f_world_split_mm_in_list (type $t4) (param $arr i32) (param $val i32) (result i32)
    (local $cnt i32) (local $i i32)
    local.get $arr
    i32.load
    local.tee $cnt
    i32.eqz
    if $empty
      i32.const 0
      return
    end
    i32.const 0
    local.set $i
    loop $chk
      local.get $arr
      i32.const 4
      i32.add
      local.get $i
      i32.const 2
      i32.shl
      i32.add
      i32.load
      local.get $val
      i32.eq
      if $hit
        i32.const 1
        return
      end
      local.get $i
      i32.const 1
      i32.add
      local.tee $i
      local.get $cnt
      i32.lt_u
      br_if $chk
    end
    i32.const 0)
  (func $f_world_sync_split_teammate_minimap_dots (type $t4) (param $self_view i32) (param $force i32) (result i32)
    (local $buf i32) (local $now f64) (local $i i32) (local $j i32) (local $cnt i32)
    (local $ptr i32) (local $ent i32) (local $pc i32) (local $skin i32) (local $bank i32)
    (local $slot i32) (local $handle i32) (local $cand_cnt i32) (local $sp_cnt i32)
    (local $cptr i32) (local $sptr i32) (local $nptr i32) (local $nlen i32)
    (local $min_s i32) (local $max_s i32) (local $mask i32) (local $dot_cnt i32)
    (local $is_sq i32) (local $nat_list i32) (local $sidx i32) (local $dx f64) (local $dy f64)
    (local $dsq f64) (local $best_h i32) (local $dup i32)
    call $f_world_split_mm_ptr
    local.tee $buf
    i32.eqz
    if $no_buf
      i32.const 0
      return
    end
    i32.const 5440332
    i32.load8_u
    i32.eqz
    if $world_off
      local.get $buf
      i32.const 0
      i32.store offset=8
      local.get $buf
      i32.const 0
      i32.store8 offset=12
      i32.const 0
      return
    end
    call $f0375_readClock
    local.set $now
    local.get $force
    i32.eqz
    local.get $buf
    i32.load8_u offset=12
    i32.and
    if $check_throttle
      local.get $now
      local.get $buf
      f64.load offset=0
      f64.sub
      f64.const 150.0
      f64.lt
      if $skip_scan
        local.get $buf
        i32.load offset=8
        return
      end
    end
    local.get $buf
    local.get $now
    f64.store offset=0
    local.get $buf
    i32.const 1
    i32.store8 offset=12
    ;; Reset temp counts
    local.get $buf
    i32.const 0
    i32.store offset=256
    local.get $buf
    i32.const 0
    i32.store offset=320
    local.get $buf
    i32.const 0
    i32.store offset=384
    local.get $buf
    i32.const 0
    i32.store offset=1216
    local.get $buf
    i32.const 0
    i32.store offset=2048
    ;; 1. Collect self entities from $self_view (or ECS view list if 0)
    local.get $self_view
    i32.eqz
    if $find_view
      i32.const 5440920
      i32.load
      if $has_v
        i32.const 5440928
        i32.load
        local.tee $ptr
        if $v_ptr
          local.get $ptr
          i32.load
          local.set $self_view
        end
      end
    end
    local.get $self_view
    if $has_self_view
      local.get $self_view
      i32.load offset=12
      local.tee $ent
      if $add_follow
        local.get $buf
        local.get $ent
        i32.store offset=260
        local.get $buf
        i32.const 1
        i32.store offset=256
      end
      local.get $self_view
      i32.load offset=80
      local.tee $cnt
      i32.const 0
      i32.gt_u
      local.get $cnt
      i32.const 8
      i32.le_u
      i32.and
      if $has_self_splits
        local.get $self_view
        i32.load offset=88
        local.tee $ptr
        if $valid_sp_list
          i32.const 0
          local.set $i
          loop $self_sp_loop
            local.get $ptr
            local.get $i
            i32.const 12
            i32.mul
            i32.add
            i32.load
            local.tee $ent
            if $push_self_sp
              local.get $buf
              i32.load offset=256
              local.tee $j
              i32.const 12
              i32.lt_u
              if $room_self
                local.get $buf
                i32.const 260
                i32.add
                local.get $j
                i32.const 2
                i32.shl
                i32.add
                local.get $ent
                i32.store
                local.get $buf
                local.get $j
                i32.const 1
                i32.add
                i32.store offset=256
              end
            end
            local.get $i
            i32.const 1
            i32.add
            local.tee $i
            local.get $cnt
            i32.lt_u
            br_if $self_sp_loop
          end
        end
      end
    end
    ;; 2. Collect Squad split candidates + native squad entity list
    i32.const 5441440
    i32.load
    if $has_squad
      i32.const 5441448
      i32.load
      local.tee $ptr
      if $sq_list
        local.get $ptr
        i32.load
        local.tee $ptr
        if $sq_obj
          i32.const 0
          local.set $i
          loop $sq_loop
            local.get $ptr
            i32.const 204
            i32.add
            local.get $i
            i32.const 1
            i32.add
            i32.const 1
            i32.const 424
            call $f_world_squad_slot_ptr
            i32.load8_u
            i32.const 1
            i32.and
            if $sq_occ
              local.get $ptr
              i32.const 12
              i32.add
              local.get $i
              i32.const 1
              i32.add
              i32.const 4
              i32.const 232
              call $f_world_squad_slot_ptr
              i32.load
              call $f_world_split_mm_resolve_handle
              local.tee $ent
              if $sq_ent
                ;; Push to squad_native (320)
                local.get $buf
                i32.load offset=320
                local.tee $j
                i32.const 15
                i32.lt_u
                if $room_sqn
                  local.get $buf
                  i32.const 324
                  i32.add
                  local.get $j
                  i32.const 2
                  i32.shl
                  i32.add
                  local.get $ent
                  i32.store
                  local.get $buf
                  local.get $j
                  i32.const 1
                  i32.add
                  i32.store offset=320
                end
                local.get $ent
                i32.load offset=68
                local.tee $pc
                if $sq_pc
                  local.get $pc
                  i32.load8_u offset=16
                  local.tee $skin
                  i32.const 9
                  i32.ge_u
                  local.get $skin
                  i32.const 13
                  i32.le_u
                  i32.and
                  if $sq_is_split
                    local.get $buf
                    i32.const 256
                    i32.add
                    local.get $ent
                    call $f_world_split_mm_in_list
                    i32.eqz
                    if $sq_not_self
                      local.get $buf
                      i32.load offset=1216
                      local.tee $j
                      i32.const 32
                      i32.lt_u
                      if $room_cand_sq
                        local.get $buf
                        i32.const 1220
                        i32.add
                        local.get $j
                        i32.const 24
                        i32.mul
                        i32.add
                        local.tee $cptr
                        local.get $ent
                        i32.store offset=0
                        local.get $cptr
                        local.get $skin
                        i32.store offset=4
                        local.get $cptr
                        i32.const 1
                        i32.store offset=8
                        local.get $cptr
                        i32.const 0
                        i32.store offset=12
                        local.get $cptr
                        i32.const 0
                        i32.store offset=16
                        local.get $cptr
                        i32.const 0
                        i32.store offset=20
                        local.get $buf
                        local.get $j
                        i32.const 1
                        i32.add
                        i32.store offset=1216
                      end
                    end
                  end
                end
              end
            end
            local.get $i
            i32.const 1
            i32.add
            local.tee $i
            i32.const 16
            i32.lt_u
            br_if $sq_loop
          end
        end
      end
    end
    ;; 3. Collect Guild split candidates (200 slots across bank0 + bank1) + native guild list
    i32.const 5441372
    i32.load
    if $has_guild
      i32.const 5441380
      i32.load
      local.tee $ptr
      if $g_list
        local.get $ptr
        i32.load
        local.tee $ptr
        if $g_obj
          i32.const 0
          local.set $i
          loop $g_loop
            local.get $i
            i32.const 100
            i32.ge_u
            if $r4 (result i32)
              local.get $ptr
              i32.const 6840
              i32.add
            else
              local.get $ptr
            end
            local.set $bank
            local.get $i
            i32.const 100
            i32.ge_u
            if $r5 (result i32)
              local.get $i
              i32.const 100
              i32.sub
            else
              local.get $i
            end
            local.set $slot
            local.get $bank
            i32.const 2444
            i32.add
            local.get $slot
            i32.add
            i32.load8_u
            i32.const 1
            i32.and
            if $g_occ
              local.get $bank
              i32.const 3568
              i32.add
              local.get $slot
              i32.const 12
              i32.mul
              i32.add
              i32.load
              local.tee $ent
              if $g_ent
                ;; Push to guild_native (384)
                local.get $buf
                i32.load offset=384
                local.tee $j
                i32.const 200
                i32.lt_u
                if $room_gn
                  local.get $buf
                  i32.const 388
                  i32.add
                  local.get $j
                  i32.const 2
                  i32.shl
                  i32.add
                  local.get $ent
                  i32.store
                  local.get $buf
                  local.get $j
                  i32.const 1
                  i32.add
                  i32.store offset=384
                end
                local.get $ent
                i32.load offset=68
                local.tee $pc
                if $g_pc
                  local.get $pc
                  i32.load8_u offset=16
                  local.tee $skin
                  i32.const 9
                  i32.ge_u
                  local.get $skin
                  i32.const 13
                  i32.le_u
                  i32.and
                  if $g_is_split
                    local.get $buf
                    i32.const 256
                    i32.add
                    local.get $ent
                    call $f_world_split_mm_in_list
                    i32.eqz
                    if $g_not_self
                      local.get $buf
                      i32.load offset=1216
                      local.tee $j
                      i32.const 32
                      i32.lt_u
                      if $room_cand_g
                        local.get $buf
                        i32.const 1220
                        i32.add
                        local.get $j
                        i32.const 24
                        i32.mul
                        i32.add
                        local.tee $cptr
                        local.get $ent
                        i32.store offset=0
                        local.get $cptr
                        local.get $skin
                        i32.store offset=4
                        local.get $cptr
                        i32.const 0
                        i32.store offset=8
                        local.get $cptr
                        local.get $bank
                        i32.const 32
                        i32.add
                        local.get $slot
                        i32.const 12
                        i32.mul
                        i32.add
                        i32.store offset=12
                        local.get $cptr
                        i32.const 0
                        i32.store offset=16
                        local.get $cptr
                        i32.const 0
                        i32.store offset=20
                        local.get $buf
                        local.get $j
                        i32.const 1
                        i32.add
                        i32.store offset=1216
                      end
                    end
                  end
                end
              end
            end
            local.get $i
            i32.const 1
            i32.add
            local.tee $i
            i32.const 200
            i32.lt_u
            br_if $g_loop
          end
        end
      end
    end
    ;; Fast exit if no teammate is currently split
    local.get $buf
    i32.load offset=1216
    local.tee $cand_cnt
    i32.eqz
    if $no_cands
      local.get $buf
      i32.const 0
      i32.store offset=8
      i32.const 0
      return
    end
    ;; 4. Scan ECS player components (5440428 count, 5440436 data) for non-self split players
    i32.const 5440428
    i32.load
    local.tee $cnt
    i32.eqz
    if $no_players
      local.get $buf
      i32.const 0
      i32.store offset=8
      i32.const 0
      return
    end
    i32.const 5440436
    i32.load
    local.tee $ptr
    i32.eqz
    if $null_players
      local.get $buf
      i32.const 0
      i32.store offset=8
      i32.const 0
      return
    end
    i32.const 0
    local.set $i
    loop $pl_loop
      local.get $ptr
      local.get $i
      i32.const 2
      i32.shl
      i32.add
      i32.load
      local.tee $pc
      if $pl_pc
        local.get $pc
        i32.load8_u offset=16
        local.tee $skin
        i32.const 9
        i32.ge_u
        local.get $skin
        i32.const 13
        i32.le_u
        i32.and
        if $pl_split
          local.get $pc
          i32.load offset=0
          local.tee $ent
          if $pl_ent
            local.get $buf
            i32.const 256
            i32.add
            local.get $ent
            call $f_world_split_mm_in_list
            i32.eqz
            if $pl_not_self
              local.get $buf
              i32.load offset=2048
              local.tee $j
              i32.const 64
              i32.lt_u
              if $room_sp
                local.get $buf
                i32.const 2052
                i32.add
                local.get $j
                i32.const 16
                i32.mul
                i32.add
                local.tee $sptr
                local.get $ent
                i32.store offset=0
                local.get $sptr
                local.get $skin
                i32.store offset=4
                local.get $sptr
                i32.const 0
                i32.store offset=8
                local.get $sptr
                i32.const 0
                i32.store offset=12
                local.get $buf
                local.get $j
                i32.const 1
                i32.add
                i32.store offset=2048
              end
            end
          end
        end
      end
      local.get $i
      i32.const 1
      i32.add
      local.tee $i
      local.get $cnt
      i32.lt_u
      br_if $pl_loop
    end
    local.get $buf
    i32.load offset=2048
    local.tee $sp_cnt
    i32.const 1
    i32.le_u
    if $too_few_sp
      local.get $buf
      i32.const 0
      i32.store offset=8
      i32.const 0
      return
    end
    ;; 5. Scan ECS name components (5440980 count, 5440988 data) and attach (nptr, nlen)
    i32.const 5440980
    i32.load
    local.tee $cnt
    if $has_names
      i32.const 5440988
      i32.load
      local.tee $ptr
      if $valid_names
        i32.const 0
        local.set $i
        loop $nm_loop
          local.get $ptr
          local.get $i
          i32.const 2
          i32.shl
          i32.add
          i32.load
          local.tee $pc
          if $nm_comp
            local.get $pc
            i32.load offset=0
            local.tee $ent
            if $nm_ent
              ;; Match against split_players
              i32.const 0
              local.set $j
              loop $match_sp
                local.get $buf
                i32.const 2052
                i32.add
                local.get $j
                i32.const 16
                i32.mul
                i32.add
                local.tee $sptr
                i32.load offset=0
                local.get $ent
                i32.eq
                if $hit_sp
                  local.get $pc
                  i32.const 12
                  i32.add
                  local.get $sptr
                  i32.const 8
                  i32.add
                  call $f_world_split_mm_read_sso
                  drop
                end
                local.get $j
                i32.const 1
                i32.add
                local.tee $j
                local.get $sp_cnt
                i32.lt_u
                br_if $match_sp
              end
              ;; Match against candidates
              i32.const 0
              local.set $j
              loop $match_cand
                local.get $buf
                i32.const 1220
                i32.add
                local.get $j
                i32.const 24
                i32.mul
                i32.add
                local.tee $cptr
                i32.load offset=0
                local.get $ent
                i32.eq
                if $hit_cand
                  local.get $pc
                  i32.const 12
                  i32.add
                  local.get $cptr
                  i32.const 16
                  i32.add
                  call $f_world_split_mm_read_sso
                  drop
                end
                local.get $j
                i32.const 1
                i32.add
                local.tee $j
                local.get $cand_cnt
                i32.lt_u
                br_if $match_cand
              end
            end
          end
          local.get $i
          i32.const 1
          i32.add
          local.tee $i
          local.get $cnt
          i32.lt_u
          br_if $nm_loop
        end
      end
    end
    ;; 6. Match missing sibling halves for each candidate and build deduplicated dot cache (max 30)
    i32.const 0
    local.set $dot_cnt
    i32.const 0
    local.set $i
    block $cands_done
      loop $cand_loop
        local.get $i
        local.get $cand_cnt
        i32.ge_u
        br_if $cands_done
        local.get $buf
        i32.const 1220
        i32.add
        local.get $i
        i32.const 24
        i32.mul
        i32.add
        local.set $cptr
        block $next_cand
          local.get $cptr
          i32.load offset=16
          local.set $nptr
          local.get $cptr
          i32.load offset=20
          local.set $nlen
          ;; Fallback to stripped guild SSO name if ECS name missing
          local.get $nlen
          i32.eqz
          if $try_fb
            local.get $cptr
            i32.load offset=12
            local.get $cptr
            i32.const 16
            i32.add
            call $f_world_split_mm_read_sso
            local.tee $nlen
            if $strip_fb
              local.get $cptr
              i32.load offset=16
              local.tee $nptr
              local.get $nlen
              call $f_world_split_mm_strip_tag_len
              local.set $nlen
            end
          end
          local.get $nlen
          i32.eqz
          br_if $next_cand
          ;; Read candidate world position into buf+3072
          local.get $cptr
          i32.load offset=0
          local.tee $ent
          local.get $buf
          i32.const 3072
          i32.add
          call $f_world_split_mm_read_pos
          i32.eqz
          br_if $next_cand
          local.get $cptr
          i32.load offset=4
          local.set $skin
          local.get $cptr
          i32.load offset=8
          local.set $is_sq
          local.get $buf
          local.get $is_sq
          if $r6 (result i32)
            i32.const 320
          else
            i32.const 384
          end
          i32.add
          local.set $nat_list
          local.get $skin
          i32.const 10
          i32.le_u
          if $two_part
            i32.const 9
            local.set $min_s
            i32.const 10
            local.set $max_s
          else
            i32.const 11
            local.set $min_s
            i32.const 13
            local.set $max_s
          end
          i32.const 1
          local.get $skin
          i32.const 9
          i32.sub
          i32.shl
          local.set $mask
          ;; Zero best_handle[0..4] at buf+3144
          i32.const 0
          local.set $sidx
          loop $zero_best
            local.get $buf
            i32.const 3144
            i32.add
            local.get $sidx
            i32.const 2
            i32.shl
            i32.add
            i32.const 0
            i32.store
            local.get $sidx
            i32.const 1
            i32.add
            local.tee $sidx
            i32.const 5
            i32.lt_u
            br_if $zero_best
          end
          ;; Pass A: mark skins already drawn natively by squad/guild
          i32.const 0
          local.set $j
          loop $mark_drawn
            local.get $buf
            i32.const 2052
            i32.add
            local.get $j
            i32.const 16
            i32.mul
            i32.add
            local.set $sptr
            local.get $sptr
            i32.load offset=12
            local.get $nlen
            i32.eq
            if $len_eq_a
              local.get $sptr
              i32.load offset=0
              local.get $ent
              i32.ne
              if $ne_ent_a
                local.get $nat_list
                local.get $sptr
                i32.load offset=0
                call $f_world_split_mm_in_list
                if $is_nat_a
                  local.get $sptr
                  i32.load offset=8
                  local.get $nptr
                  local.get $nlen
                  call $f0378_memcmp
                  i32.eqz
                  if $same_nm_a
                    local.get $mask
                    i32.const 1
                    local.get $sptr
                    i32.load offset=4
                    i32.const 9
                    i32.sub
                    i32.shl
                    i32.or
                    local.set $mask
                  end
                end
              end
            end
            local.get $j
            i32.const 1
            i32.add
            local.tee $j
            local.get $sp_cnt
            i32.lt_u
            br_if $mark_drawn
          end
          ;; Pass B: find closest missing sibling for each skin in [min_s..max_s]
          i32.const 0
          local.set $j
          loop $find_sibs
            local.get $buf
            i32.const 2052
            i32.add
            local.get $j
            i32.const 16
            i32.mul
            i32.add
            local.set $sptr
            block $skip_sp
              local.get $sptr
              i32.load offset=12
              local.get $nlen
              i32.ne
              br_if $skip_sp
              local.get $sptr
              i32.load offset=4
              local.tee $slot
              local.get $min_s
              i32.lt_u
              local.get $slot
              local.get $max_s
              i32.gt_u
              i32.or
              br_if $skip_sp
              local.get $slot
              i32.const 9
              i32.sub
              local.set $sidx
              local.get $mask
              i32.const 1
              local.get $sidx
              i32.shl
              i32.and
              br_if $skip_sp
              local.get $sptr
              i32.load offset=0
              local.tee $pc
              local.get $ent
              i32.eq
              br_if $skip_sp
              local.get $nat_list
              local.get $pc
              call $f_world_split_mm_in_list
              br_if $skip_sp
              local.get $sptr
              i32.load offset=8
              local.get $nptr
              local.get $nlen
              call $f0378_memcmp
              br_if $skip_sp
              local.get $pc
              i32.load offset=28
              local.tee $handle
              i32.const 32768
              i32.lt_u
              br_if $skip_sp
              local.get $pc
              local.get $buf
              i32.const 3088
              i32.add
              call $f_world_split_mm_read_pos
              i32.eqz
              br_if $skip_sp
              local.get $buf
              f64.load offset=3088
              local.get $buf
              f64.load offset=3072
              f64.sub
              local.set $dx
              local.get $buf
              f64.load offset=3096
              local.get $buf
              f64.load offset=3080
              f64.sub
              local.set $dy
              local.get $dx
              local.get $dx
              f64.mul
              local.get $dy
              local.get $dy
              f64.mul
              f64.add
              local.set $dsq
              local.get $buf
              i32.const 3144
              i32.add
              local.get $sidx
              i32.const 2
              i32.shl
              i32.add
              i32.load
              i32.eqz
              local.get $dsq
              local.get $buf
              i32.const 3104
              i32.add
              local.get $sidx
              i32.const 3
              i32.shl
              i32.add
              f64.load
              f64.lt
              i32.or
              if $better_sib
                local.get $buf
                i32.const 3104
                i32.add
                local.get $sidx
                i32.const 3
                i32.shl
                i32.add
                local.get $dsq
                f64.store
                local.get $buf
                i32.const 3144
                i32.add
                local.get $sidx
                i32.const 2
                i32.shl
                i32.add
                local.get $handle
                i32.store
              end
            end
            local.get $j
            i32.const 1
            i32.add
            local.tee $j
            local.get $sp_cnt
            i32.lt_u
            br_if $find_sibs
          end
          ;; Emit best siblings into dot cache, deduplicating by handle & preferring Squad pink
          i32.const 0
          local.set $sidx
          loop $emit_sibs
            local.get $buf
            i32.const 3144
            i32.add
            local.get $sidx
            i32.const 2
            i32.shl
            i32.add
            i32.load
            local.tee $best_h
            if $has_best
              i32.const 0
              local.set $dup
              i32.const 0
              local.set $j
              block $dup_done
                loop $dup_loop
                  local.get $j
                  local.get $dot_cnt
                  i32.ge_u
                  br_if $dup_done
                  local.get $buf
                  i32.const 16
                  i32.add
                  local.get $j
                  i32.const 3
                  i32.shl
                  i32.add
                  local.tee $ptr
                  i32.load offset=0
                  local.get $best_h
                  i32.eq
                  if $found_dup
                    local.get $is_sq
                    if $upgrade_sq
                      local.get $ptr
                      i32.const 1
                      i32.store8 offset=4
                    end
                    i32.const 1
                    local.set $dup
                    br $dup_done
                  end
                  local.get $j
                  i32.const 1
                  i32.add
                  local.set $j
                  br $dup_loop
                end
              end
              local.get $dup
              i32.eqz
              local.get $dot_cnt
              i32.const 30
              i32.lt_u
              i32.and
              if $append_dot
                local.get $buf
                i32.const 16
                i32.add
                local.get $dot_cnt
                i32.const 3
                i32.shl
                i32.add
                local.tee $ptr
                local.get $best_h
                i32.store offset=0
                local.get $ptr
                local.get $is_sq
                i32.store8 offset=4
                local.get $dot_cnt
                i32.const 1
                i32.add
                local.set $dot_cnt
              end
            end
            local.get $sidx
            i32.const 1
            i32.add
            local.tee $sidx
            i32.const 5
            i32.lt_u
            br_if $emit_sibs
          end
        end
        local.get $i
        i32.const 1
        i32.add
        local.set $i
        br $cand_loop
      end
    end
    local.get $buf
    local.get $dot_cnt
    i32.store offset=8
    local.get $dot_cnt)
  (func $f_world_draw_split_teammate_minimap_dots (type $t0) (param $ctx984 i32) (param $self_view i32)
    (local $buf i32) (local $cnt i32) (local $i i32) (local $slot i32)
    (local $ent i32) (local $tx i32) (local $pc i32) (local $rgb i32)
    local.get $self_view
    i32.const 0
    call $f_world_sync_split_teammate_minimap_dots
    local.tee $cnt
    i32.eqz
    if $no_dots
      return
    end
    call $f_world_split_mm_ptr
    local.set $buf
    i32.const 0
    local.set $i
    block $draw_done
      loop $draw_loop
        local.get $i
        local.get $cnt
        i32.ge_u
        br_if $draw_done
        local.get $buf
        i32.const 16
        i32.add
        local.get $i
        i32.const 3
        i32.shl
        i32.add
        local.tee $slot
        i32.load offset=0
        call $f_world_split_mm_resolve_handle
        local.tee $ent
        if $valid_ent
          local.get $ent
          i32.load offset=84
          local.tee $tx
          if $valid_tx
            local.get $ent
            i32.load offset=68
            local.tee $pc
            if $valid_pc
              i32.const 442971
              i32.const 442968
              local.get $slot
              i32.load8_u offset=4
              select
              local.set $rgb
              local.get $ctx984
              local.get $tx
              local.get $pc
              i32.load8_u offset=16
              local.get $rgb
              call $f0870_drawHudArcOverlay
            end
          end
        end
        local.get $i
        i32.const 1
        i32.add
        local.set $i
        br $draw_loop
      end
    end)
  ;; Map 1-based Squad teammate slot index (1..16) inside 640-byte SquadComponent:
  ;; slots 0..3 stay at original offsets (0..243); extra slots 4..15 live at 244..639.
  (func $f_world_squad_slot_ptr (type $t9) (param $base i32) (param $idx1 i32) (param $stride i32) (param $bank1_delta i32) (result i32)
    (local $idx i32)
    local.get $idx1
    i32.const 1
    i32.le_u
    if $cl_lo
      i32.const 0
      local.set $idx
    else
      local.get $idx1
      i32.const 16
      i32.gt_u
      if $cl_hi
        i32.const 15
        local.set $idx
      else
        local.get $idx1
        i32.const 1
        i32.sub
        local.set $idx
      end
    end
    local.get $idx
    i32.const 4
    i32.lt_u
    if $bank0 (result i32)
      local.get $base
      local.get $idx
      local.get $stride
      i32.mul
      i32.add
    else
      local.get $base
      local.get $bank1_delta
      i32.add
      local.get $idx
      i32.const 4
      i32.sub
      local.get $stride
      i32.mul
      i32.add
    end)
  ;; Free long libc++ SSO strings stored in extra SquadComponent slots 4..15 (names +340..483, guild tags +484..627).
  (func $f_world_squad_free_extra (type $t1) (param $comp i32)
    (local $ptr i32) (local $end i32) (local $sptr i32)
    local.get $comp
    i32.eqz
    if $null_comp
      return
    end
    local.get $comp
    i32.const 340
    i32.add
    local.set $ptr
    local.get $comp
    i32.const 628
    i32.add
    local.set $end
    loop $free_loop
      local.get $ptr
      i32.load8_s offset=11
      i32.const 0
      i32.lt_s
      if $is_long
        local.get $ptr
        i32.load
        local.tee $sptr
        if $nonnull
          local.get $sptr
          call $f0362_free
        end
      end
      local.get $ptr
      i32.const 12
      i32.add
      local.tee $ptr
      local.get $end
      i32.lt_u
      br_if $free_loop
    end)
  ;; Return 1 if any occupied SquadComponent slot (0..15) resolves to a live entity whose player component == $target_pc.
  (func $f_world_squad_has_flower (type $t4) (param $comp i32) (param $target_pc i32) (result i32)
    (local $i i32) (local $h i32) (local $table i32) (local $chunk i32) (local $ent i32)
    local.get $comp
    i32.eqz
    local.get $target_pc
    i32.eqz
    i32.or
    if $bad_args
      i32.const 0
      return
    end
    local.get $comp
    i32.load
    local.tee $table
    i32.eqz
    if $no_scene
      i32.const 0
      return
    end
    local.get $table
    i32.load
    local.tee $table
    i32.eqz
    if $no_table
      i32.const 0
      return
    end
    i32.const 0
    local.set $i
    loop $slot_loop
      local.get $comp
      i32.const 204
      i32.add
      local.get $i
      i32.const 1
      i32.add
      i32.const 1
      i32.const 424
      call $f_world_squad_slot_ptr
      i32.load8_u
      i32.const 1
      i32.and
      if $is_occ
        local.get $comp
        i32.const 12
        i32.add
        local.get $i
        i32.const 1
        i32.add
        i32.const 4
        i32.const 232
        call $f_world_squad_slot_ptr
        i32.load
        local.tee $h
        i32.const 32768
        i32.ge_u
        if $valid_h
          local.get $table
          local.get $h
          i32.const 7
          i32.shr_u
          i32.const 252
          i32.and
          i32.add
          i32.const 1504
          i32.add
          i32.load
          local.tee $chunk
          if $valid_chunk
            local.get $chunk
            local.get $h
            i32.const 511
            i32.and
            i32.const 408
            i32.mul
            i32.add
            local.tee $ent
            i32.load offset=28
            local.get $h
            i32.xor
            i32.const 32767
            i32.le_u
            if $valid_gen
              local.get $ent
              i32.load offset=68
              local.get $target_pc
              i32.eq
              if $matched
                i32.const 1
                return
              end
            end
          end
        end
      end
      local.get $i
      i32.const 1
      i32.add
      local.tee $i
      i32.const 16
      i32.lt_u
      br_if $slot_loop
    end
    i32.const 0)
  ;; Return 1 if any occupied SquadComponent slot (0..15) has player_id == $target_id.
  (func $f_world_squad_has_player_id (type $t4) (param $comp i32) (param $target_id i32) (result i32)
    (local $i i32)
    local.get $comp
    i32.eqz
    if $null_comp
      i32.const 0
      return
    end
    i32.const 0
    local.set $i
    loop $id_loop
      local.get $comp
      i32.const 204
      i32.add
      local.get $i
      i32.const 1
      i32.add
      i32.const 1
      i32.const 424
      call $f_world_squad_slot_ptr
      i32.load8_u
      i32.const 1
      i32.and
      if $occ
        local.get $comp
        i32.const 44
        i32.add
        local.get $i
        i32.const 1
        i32.add
        i32.const 4
        i32.const 248
        call $f_world_squad_slot_ptr
        i32.load
        local.get $target_id
        i32.eq
        if $hit
          i32.const 1
          return
        end
      end
      local.get $i
      i32.const 1
      i32.add
      local.tee $i
      i32.const 16
      i32.lt_u
      br_if $id_loop
    end
    i32.const 0)
  ;; Draw pink minimap dots for all 16 SquadComponent slots, skipping self & self split flowers.
  (func $f_world_draw_squad_minimap_dots (type $t3) (param $hud_ctx i32) (param $comp i32) (param $self_view i32)
    (local $i i32) (local $h i32) (local $table i32) (local $chunk i32) (local $ent i32)
    (local $pc i32) (local $flower_ent i32) (local $tx i32) (local $n i32) (local $p i32) (local $end i32)
    local.get $comp
    i32.eqz
    if $null_comp
      return
    end
    local.get $comp
    i32.load
    local.tee $table
    i32.eqz
    if $no_scene
      return
    end
    local.get $table
    i32.load
    local.tee $table
    i32.eqz
    if $no_table
      return
    end
    i32.const 0
    local.set $i
    loop $dot_loop
      block $next_slot
        local.get $comp
        i32.const 204
        i32.add
        local.get $i
        i32.const 1
        i32.add
        i32.const 1
        i32.const 424
        call $f_world_squad_slot_ptr
        i32.load8_u
        i32.const 1
        i32.and
        i32.eqz
        br_if $next_slot
        local.get $comp
        i32.const 12
        i32.add
        local.get $i
        i32.const 1
        i32.add
        i32.const 4
        i32.const 232
        call $f_world_squad_slot_ptr
        i32.load
        local.tee $h
        i32.const 32768
        i32.lt_u
        br_if $next_slot
        local.get $table
        local.get $h
        i32.const 7
        i32.shr_u
        i32.const 252
        i32.and
        i32.add
        i32.const 1504
        i32.add
        i32.load
        local.tee $chunk
        i32.eqz
        br_if $next_slot
        local.get $chunk
        local.get $h
        i32.const 511
        i32.and
        i32.const 408
        i32.mul
        i32.add
        local.tee $ent
        i32.load offset=28
        local.get $h
        i32.xor
        i32.const 32767
        i32.gt_u
        br_if $next_slot
        local.get $ent
        i32.load offset=68
        local.tee $pc
        i32.eqz
        br_if $next_slot
        local.get $pc
        i32.load
        local.tee $flower_ent
        i32.eqz
        br_if $next_slot
        block $not_self
          local.get $self_view
          i32.eqz
          br_if $not_self
          local.get $self_view
          i32.load offset=12
          local.get $flower_ent
          i32.eq
          br_if $next_slot
          local.get $self_view
          i32.load offset=80
          local.tee $n
          i32.eqz
          br_if $not_self
          local.get $self_view
          i32.load offset=88
          local.tee $p
          i32.eqz
          br_if $not_self
          local.get $p
          local.get $n
          i32.const 12
          i32.mul
          i32.add
          local.set $end
          loop $chk_splits
            local.get $p
            i32.load
            local.get $flower_ent
            i32.eq
            br_if $next_slot
            local.get $p
            i32.const 12
            i32.add
            local.tee $p
            local.get $end
            i32.ne
            br_if $chk_splits
          end
        end
        local.get $flower_ent
        i32.load offset=84
        local.tee $tx
        i32.eqz
        br_if $next_slot
        local.get $hud_ctx
        local.get $tx
        local.get $pc
        i32.load8_u offset=16
        i32.const 442971
        call $f0870_drawHudArcOverlay
      end
      local.get $i
      i32.const 1
      i32.add
      local.tee $i
      i32.const 16
      i32.lt_u
      br_if $dot_loop
    end)
  ;; Return 21-entry Assembler recipe table (bridge+16384): 0..19 copied once from built-in 5336624, 20 = dynamic custom slot.
  (func $f_world_assembler_table_ptr (type $t8) (result i32)
    (local $bridge i32) (local $tbl i32)
    call $f_world_ui_bridge_ptr
    local.tee $bridge
    i32.const 16384
    i32.add
    local.set $tbl
    local.get $bridge
    i32.load8_u offset=18240
    i32.eqz
    if $copy_once
      local.get $tbl
      i32.const 5336624
      i32.const 1760
      call $f0365_memcpy
      drop
      local.get $bridge
      i32.const 1
      i32.store8 offset=18240
    end
    local.get $tbl)
  ;; Return per-ingredient rarity override (byte +1 == rarity+1) if nonzero, else default NPC rarity.
  (func $f_world_asm_ing_rarity (type $t4) (param $ing i32) (param $def_rarity i32) (result i32)
    (local $v i32)
    local.get $ing
    i32.load8_u offset=1
    local.tee $v
    if $has_override
      local.get $v
      i32.const 1
      i32.sub
      return
    end
    local.get $def_rarity)
  ;; Decode custom Assembler recipe server command (id 101) into recipe slot 20 (bridge+16384+1760).
  ;; Wire format: u8 in_n, in_n*(u8 type, u8 rarity, varuint count), u8 out_n, out_n*(u8 type, u8 rarity, varuint count).
  (func $f_world_decode_custom_assembler (type $t1) (param $reader i32)
    (local $slot i32) (local $buf i32) (local $len i32) (local $pos i32)
    (local $cnt i32) (local $i i32) (local $t i32) (local $r i32) (local $c i32)
    (local $shift i32) (local $b i32) (local $dst i32)
    call $f_world_assembler_table_ptr
    i32.const 1760
    i32.add
    local.tee $slot
    i32.const 0
    i32.const 88
    call $f0396_memset
    drop
    local.get $reader
    i32.load offset=0
    local.set $buf
    local.get $reader
    i32.load offset=4
    local.set $len
    local.get $reader
    i32.load offset=8
    local.set $pos
    local.get $reader
    i32.load offset=12
    if $align_byte
      local.get $reader
      i32.const 0
      i32.store offset=12
      local.get $pos
      i32.const 1
      i32.add
      local.set $pos
    end
    ;; Read in_n
    i32.const 0
    local.set $cnt
    local.get $pos
    local.get $len
    i32.lt_u
    if $rd_in_n
      local.get $buf
      local.get $pos
      i32.add
      i32.load8_u
      local.set $cnt
      local.get $pos
      i32.const 1
      i32.add
      local.set $pos
    end
    local.get $slot
    local.get $cnt
    i32.const 5
    local.get $cnt
    i32.const 5
    i32.lt_u
    select
    i32.store8 offset=0
    i32.const 0
    local.set $i
    block $in_done
      loop $in_loop
        local.get $i
        local.get $cnt
        i32.ge_u
        br_if $in_done
        i32.const 0
        local.set $t
        local.get $pos
        local.get $len
        i32.lt_u
        if $rd_in_t
          local.get $buf
          local.get $pos
          i32.add
          i32.load8_u
          local.set $t
          local.get $pos
          i32.const 1
          i32.add
          local.set $pos
        end
        i32.const 0
        local.set $r
        local.get $pos
        local.get $len
        i32.lt_u
        if $rd_in_r
          local.get $buf
          local.get $pos
          i32.add
          i32.load8_u
          local.set $r
          local.get $pos
          i32.const 1
          i32.add
          local.set $pos
        end
        i32.const 0
        local.set $c
        i32.const 0
        local.set $shift
        block $in_vu_done
          loop $in_vu
            local.get $pos
            local.get $len
            i32.ge_u
            br_if $in_vu_done
            local.get $buf
            local.get $pos
            i32.add
            i32.load8_u
            local.set $b
            local.get $pos
            i32.const 1
            i32.add
            local.set $pos
            local.get $c
            local.get $b
            i32.const 127
            i32.and
            local.get $shift
            i32.shl
            i32.or
            local.set $c
            local.get $b
            i32.const 128
            i32.and
            i32.eqz
            local.get $shift
            i32.const 28
            i32.ge_u
            i32.or
            br_if $in_vu_done
            local.get $shift
            i32.const 7
            i32.add
            local.set $shift
            br $in_vu
          end
        end
        local.get $i
        i32.const 5
        i32.lt_u
        if $st_in
          local.get $slot
          i32.const 4
          i32.add
          local.get $i
          i32.const 3
          i32.shl
          i32.add
          local.tee $dst
          local.get $t
          i32.store8 offset=0
          local.get $dst
          local.get $r
          i32.const 0
          local.get $r
          i32.const 9
          i32.le_u
          select
          i32.const 1
          i32.add
          i32.store8 offset=1
          local.get $dst
          local.get $c
          i32.const 1
          local.get $c
          i32.const 0
          i32.ne
          select
          i32.store offset=4
        end
        local.get $i
        i32.const 1
        i32.add
        local.set $i
        br $in_loop
      end
    end
    ;; Read out_n
    i32.const 0
    local.set $cnt
    local.get $pos
    local.get $len
    i32.lt_u
    if $rd_out_n
      local.get $buf
      local.get $pos
      i32.add
      i32.load8_u
      local.set $cnt
      local.get $pos
      i32.const 1
      i32.add
      local.set $pos
    end
    local.get $slot
    local.get $cnt
    i32.const 5
    local.get $cnt
    i32.const 5
    i32.lt_u
    select
    i32.store8 offset=44
    i32.const 0
    local.set $i
    block $out_done
      loop $out_loop
        local.get $i
        local.get $cnt
        i32.ge_u
        br_if $out_done
        i32.const 0
        local.set $t
        local.get $pos
        local.get $len
        i32.lt_u
        if $rd_out_t
          local.get $buf
          local.get $pos
          i32.add
          i32.load8_u
          local.set $t
          local.get $pos
          i32.const 1
          i32.add
          local.set $pos
        end
        i32.const 0
        local.set $r
        local.get $pos
        local.get $len
        i32.lt_u
        if $rd_out_r
          local.get $buf
          local.get $pos
          i32.add
          i32.load8_u
          local.set $r
          local.get $pos
          i32.const 1
          i32.add
          local.set $pos
        end
        i32.const 0
        local.set $c
        i32.const 0
        local.set $shift
        block $out_vu_done
          loop $out_vu
            local.get $pos
            local.get $len
            i32.ge_u
            br_if $out_vu_done
            local.get $buf
            local.get $pos
            i32.add
            i32.load8_u
            local.set $b
            local.get $pos
            i32.const 1
            i32.add
            local.set $pos
            local.get $c
            local.get $b
            i32.const 127
            i32.and
            local.get $shift
            i32.shl
            i32.or
            local.set $c
            local.get $b
            i32.const 128
            i32.and
            i32.eqz
            local.get $shift
            i32.const 28
            i32.ge_u
            i32.or
            br_if $out_vu_done
            local.get $shift
            i32.const 7
            i32.add
            local.set $shift
            br $out_vu
          end
        end
        local.get $i
        i32.const 5
        i32.lt_u
        if $st_out
          local.get $slot
          i32.const 48
          i32.add
          local.get $i
          i32.const 3
          i32.shl
          i32.add
          local.tee $dst
          local.get $t
          i32.store8 offset=0
          local.get $dst
          local.get $r
          i32.const 0
          local.get $r
          i32.const 9
          i32.le_u
          select
          i32.const 1
          i32.add
          i32.store8 offset=1
          local.get $dst
          local.get $c
          i32.const 1
          local.get $c
          i32.const 0
          i32.ne
          select
          i32.store offset=4
        end
        local.get $i
        i32.const 1
        i32.add
        local.set $i
        br $out_loop
      end
    end
    local.get $reader
    local.get $pos
    i32.store offset=8)
  ;; Draw native scrollable multi-language Server Guide (+ Suggestions + GitHub at bottom) as the sole Settings -> Credits content.
  ;; Uses 9 native UiControls (+25216..+30975) and 20 native StyledTexts (+30976..+32255) in $g_world_ui_bridge_ptr.
  ;; Static pointer tables in 20_data.wat: urls=11829408 (9*u32), locales=11829444 (7*11*u32).
  (func $f_world_draw_credits_server_guide (type $t32) (param $ctx i32) (param $start_y f32) (param $col_w f32) (param $clip_min_y f32) (param $clip_max_y f32)
    (local $bridge i32) (local $frame i32) (local $i i32) (local $ctrl i32) (local $st i32)
    (local $url_ptr i32) (local $locale i32) (local $lptr i32) (local $llen i32) (local $flag i32)
    (local $c0 i32) (local $c1 i32) (local $c3 i32) (local $c4 i32) (local $ltab i32)
    (local $ctx_alpha f64)
    (local $saved0 i64) (local $saved8 i64) (local $saved16 i64)
    (local $btn_w f32) (local $btn_x f32) (local $btn_y f32) (local $hit_top f32) (local $hit_bot f32)
    (local $tw f32)
    local.get $ctx
    f64.load offset=168
    local.tee $ctx_alpha
    f64.const 0.01
    f64.le
    if $invisible
      return
    end
    call $f_world_ui_bridge_ptr
    local.set $bridge
    ;; Detect active client locale (0=en, 1=ja, 2=pt, 3=ru, 4=vi, 5=zh_CN, 6=zh_TW) from 5989556/5989568
    i32.const 0
    local.set $locale
    i32.const 5989568
    i32.load8_u
    if $lang_ready
      i32.const 5989567
      i32.load8_s
      local.tee $flag
      i32.const 0
      i32.lt_s
      if $long_lang
        i32.const 5989556
        i32.load
        local.set $lptr
        i32.const 5989560
        i32.load
        local.set $llen
      else
        i32.const 5989556
        local.set $lptr
        local.get $flag
        local.set $llen
      end
      local.get $llen
      i32.const 2
      i32.ge_u
      local.get $lptr
      i32.const 0
      i32.ne
      i32.and
      if $chk_lang
        local.get $lptr
        i32.load8_u offset=0
        i32.const 32
        i32.or
        local.set $c0
        local.get $lptr
        i32.load8_u offset=1
        i32.const 32
        i32.or
        local.set $c1
        local.get $c0
        i32.const 106 ;; 'j'
        i32.eq
        local.get $c1
        i32.const 97 ;; 'a'
        i32.eq
        i32.and
        if $is_ja
          i32.const 1
          local.set $locale
        else
          local.get $c0
          i32.const 112 ;; 'p'
          i32.eq
          local.get $c1
          i32.const 116 ;; 't'
          i32.eq
          i32.and
          if $is_pt
            i32.const 2
            local.set $locale
          else
            local.get $c0
            i32.const 114 ;; 'r'
            i32.eq
            local.get $c1
            i32.const 117 ;; 'u'
            i32.eq
            i32.and
            if $is_ru
              i32.const 3
              local.set $locale
            else
              local.get $c0
              i32.const 118 ;; 'v'
              i32.eq
              local.get $c1
              i32.const 105 ;; 'i'
              i32.eq
              i32.and
              if $is_vi
                i32.const 4
                local.set $locale
              else
                local.get $c0
                i32.const 122 ;; 'z'
                i32.eq
                local.get $c1
                i32.const 104 ;; 'h'
                i32.eq
                i32.and
                if $is_zh
                  i32.const 5
                  local.set $locale
                  local.get $llen
                  i32.const 5
                  i32.ge_u
                  if $chk_zh_region
                    local.get $lptr
                    i32.load8_u offset=3
                    i32.const 32
                    i32.or
                    local.set $c3
                    local.get $lptr
                    i32.load8_u offset=4
                    i32.const 32
                    i32.or
                    local.set $c4
                    local.get $c3
                    i32.const 116 ;; 't'
                    i32.eq
                    local.get $c4
                    i32.const 119 ;; 'w'
                    i32.eq
                    i32.and
                    local.get $c3
                    i32.const 104 ;; 'h'
                    i32.eq
                    local.get $c4
                    i32.const 107 ;; 'k'
                    i32.eq
                    i32.and
                    i32.or
                    if $is_zh_tw_hk
                      i32.const 6
                      local.set $locale
                    else
                      local.get $llen
                      i32.const 7
                      i32.ge_u
                      if $chk_zh_hant
                        local.get $c3
                        i32.const 104 ;; 'h'
                        i32.eq
                        local.get $c4
                        i32.const 97 ;; 'a'
                        i32.eq
                        i32.and
                        local.get $lptr
                        i32.load8_u offset=5
                        i32.const 32
                        i32.or
                        i32.const 110 ;; 'n'
                        i32.eq
                        i32.and
                        local.get $lptr
                        i32.load8_u offset=6
                        i32.const 32
                        i32.or
                        i32.const 116 ;; 't'
                        i32.eq
                        i32.and
                        if $is_zh_hant
                          i32.const 6
                          local.set $locale
                        end
                      end
                    end
                  end
                end
              end
            end
          end
        end
      end
    end
    ;; Lazy init / re-init StyledTexts whenever locale changes (stored as locale + 1 at bridge+18244)
    local.get $bridge
    i32.load8_u offset=18244
    local.get $locale
    i32.const 1
    i32.add
    i32.ne
    if $init_texts
      i32.const 11829444
      local.get $locale
      i32.const 44
      i32.mul
      i32.add
      local.set $ltab
      local.get $bridge
      i32.const 30976
      i32.add
      local.get $ltab
      i32.load offset=0
      i32.const 16777215 ;; #ffffff
      f32.const 18.0
      call $f_world_ui_set_styled_text
      local.get $bridge
      i32.const 31040
      i32.add
      local.get $ltab
      i32.load offset=4
      i32.const 15395562 ;; #eaeaea
      f32.const 12.0
      call $f_world_ui_set_styled_text
      i32.const 0
      local.set $i
      loop $init_link_st
        local.get $bridge
        i32.const 31104
        i32.add
        local.get $i
        i32.const 64
        i32.mul
        i32.add
        local.get $ltab
        i32.const 8
        i32.add
        local.get $i
        i32.const 2
        i32.shl
        i32.add
        i32.load
        i32.const 16777215 ;; #ffffff
        f32.const 14.0
        call $f_world_ui_set_styled_text
        local.get $bridge
        i32.const 31680
        i32.add
        local.get $i
        i32.const 64
        i32.mul
        i32.add
        i32.const 11829408
        local.get $i
        i32.const 2
        i32.shl
        i32.add
        i32.load
        i32.const 16772828 ;; #dceeff
        f32.const 11.0
        call $f_world_ui_set_styled_text
        local.get $i
        i32.const 1
        i32.add
        local.tee $i
        i32.const 9
        i32.lt_u
        br_if $init_link_st
      end
      local.get $bridge
      local.get $locale
      i32.const 1
      i32.add
      i32.store8 offset=18244
    end
    ;; Save transform and allocate scratch stack frame (512B)
    local.get $ctx
    i64.load offset=0
    local.set $saved0
    local.get $ctx
    i64.load offset=8
    local.set $saved8
    local.get $ctx
    i64.load offset=16
    local.set $saved16
    global.get $g0
    i32.const 512
    i32.sub
    local.tee $frame
    global.set $g0
    ;; Draw localized section title at start_y + 0.0
    local.get $start_y
    f32.const 26.0
    f32.add
    local.get $clip_min_y
    f32.gt
    local.get $start_y
    local.get $clip_max_y
    f32.lt
    i32.and
    if $draw_title
      local.get $bridge
      i32.const 30976
      i32.add
      local.tee $st
      call $f0389_measureTextWidthCached
      f32.const 8.0
      f32.add
      local.set $tw
      local.get $ctx
      local.get $col_w
      local.get $tw
      f32.sub
      f32.const 0.5
      f32.mul
      local.get $start_y
      call $f_world_ui_translate_ctx
      local.get $st
      local.get $ctx
      call $f0401_drawStyledText
    end
    ;; Compute centered button width & x
    local.get $col_w
    f32.const 20.0
    f32.sub
    f32.const 310.0
    f32.min
    f32.const 120.0
    f32.max
    local.tee $btn_w
    local.get $col_w
    local.get $btn_w
    f32.sub
    f32.const 0.5
    f32.mul
    local.set $btn_x
    drop
    ;; Draw 9 clickable native link buttons (7 Server Guide links + Suggestions + GitHub at bottom)
    i32.const 0
    local.set $i
    loop $link_loop
      local.get $bridge
      i32.const 25216
      i32.add
      local.get $i
      i32.const 640
      i32.mul
      i32.add
      local.set $ctrl
      ;; Check native click on previous frame's hit-box
      block $no_click
        local.get $ctx_alpha
        f64.const 0.1
        f64.le
        br_if $no_click
        local.get $ctrl
        i32.load offset=448
        i32.const 5438104
        i32.load
        i32.ne
        br_if $no_click
        local.get $ctrl
        i32.load8_u offset=440
        local.get $ctrl
        i32.load offset=512
        i32.or
        i32.eqz
        br_if $no_click
        i32.const 11829408
        local.get $i
        i32.const 2
        i32.shl
        i32.add
        i32.load
        local.set $url_ptr
        local.get $frame
        local.get $url_ptr
        i32.store offset=480
        i32.const 4615539
        i32.const 4609864
        local.get $frame
        i32.const 480
        i32.add
        call $f0000_emscripten_asm_const_int
        drop
      end
      local.get $start_y
      f32.const 28.0
      f32.add
      local.get $i
      f32.convert_i32_u
      f32.const 50.0
      f32.mul
      f32.add
      local.tee $btn_y
      local.get $clip_min_y
      f32.max
      local.set $hit_top
      local.get $btn_y
      f32.const 44.0
      f32.add
      local.get $clip_max_y
      f32.min
      local.set $hit_bot
      local.get $hit_bot
      local.get $hit_top
      f32.gt
      if $draw_btn
        ;; Restore base transform & translate to (btn_x, btn_y)
        local.get $ctx
        local.get $saved0
        i64.store offset=0
        local.get $ctx
        local.get $saved8
        i64.store offset=8
        local.get $ctx
        local.get $saved16
        i64.store offset=16
        local.get $ctx
        local.get $btn_x
        local.get $btn_y
        call $f_world_ui_translate_ctx
        ;; Reset button fill color #aaaaaa at frame+464 ($f0470 mutates RGB in-place on hover/press)
        local.get $frame
        i32.const 11184810
        i32.store offset=464
        ;; Draw native rounded button (without unclipped hit registration)
        local.get $ctx
        local.get $ctrl
        local.get $frame
        i32.const 464
        i32.add
        f32.const 4.0
        f32.const 4.0
        f32.const 0.0
        f32.const 0.0
        local.get $btn_w
        f32.const 44.0
        i32.const 0
        i32.const 0
        call $f0470_drawRoundedControl
        ;; Register clipped hit-box inside visible scroll viewport
        local.get $ctx_alpha
        f64.const 0.1
        f64.gt
        if $reg_hit
          local.get $ctx
          local.get $ctrl
          local.get $frame
          f32.const 0.0
          local.get $hit_top
          local.get $btn_y
          f32.sub
          local.get $btn_w
          local.get $hit_bot
          local.get $hit_top
          f32.sub
          call $f_world_ui_register_rect_control
        end
        ;; Draw centered link label (14px #ffffff)
        local.get $bridge
        i32.const 31104
        i32.add
        local.get $i
        i32.const 64
        i32.mul
        i32.add
        local.tee $st
        call $f0389_measureTextWidthCached
        f32.const 6.0
        f32.add
        local.set $tw
        local.get $ctx
        local.get $saved0
        i64.store offset=0
        local.get $ctx
        local.get $saved8
        i64.store offset=8
        local.get $ctx
        local.get $saved16
        i64.store offset=16
        local.get $ctx
        local.get $btn_x
        local.get $btn_w
        local.get $tw
        f32.sub
        f32.const 0.5
        f32.mul
        f32.add
        local.get $btn_y
        f32.const 5.0
        f32.add
        call $f_world_ui_translate_ctx
        local.get $st
        local.get $ctx
        call $f0401_drawStyledText
        ;; Draw centered URL subtitle (11px #dceeff)
        local.get $bridge
        i32.const 31680
        i32.add
        local.get $i
        i32.const 64
        i32.mul
        i32.add
        local.tee $st
        call $f0389_measureTextWidthCached
        f32.const 4.0
        f32.add
        local.set $tw
        local.get $ctx
        local.get $saved0
        i64.store offset=0
        local.get $ctx
        local.get $saved8
        i64.store offset=8
        local.get $ctx
        local.get $saved16
        i64.store offset=16
        local.get $ctx
        local.get $btn_x
        local.get $btn_w
        local.get $tw
        f32.sub
        f32.const 0.5
        f32.mul
        f32.add
        local.get $btn_y
        f32.const 24.0
        f32.add
        call $f_world_ui_translate_ctx
        local.get $st
        local.get $ctx
        call $f0401_drawStyledText
      end
      local.get $i
      i32.const 1
      i32.add
      local.tee $i
      i32.const 9
      i32.lt_u
      br_if $link_loop
    end
    ;; Draw localized open-source footer note at start_y + 482.0
    local.get $start_y
    f32.const 504.0
    f32.add
    local.get $clip_min_y
    f32.gt
    local.get $start_y
    f32.const 432.0
    f32.add
    local.get $clip_max_y
    f32.lt
    i32.and
    if $draw_note
      local.get $bridge
      i32.const 31040
      i32.add
      local.tee $st
      call $f0389_measureTextWidthCached
      f32.const 6.0
      f32.add
      local.set $tw
      local.get $ctx
      local.get $saved0
      i64.store offset=0
      local.get $ctx
      local.get $saved8
      i64.store offset=8
      local.get $ctx
      local.get $saved16
      i64.store offset=16
      local.get $ctx
      local.get $col_w
      local.get $tw
      f32.sub
      f32.const 0.5
      f32.mul
      local.get $start_y
      f32.const 482.0
      f32.add
      call $f_world_ui_translate_ctx
      local.get $st
      local.get $ctx
      call $f0401_drawStyledText
    end
    ;; Restore original transform cleanly
    local.get $ctx
    local.get $saved0
    i64.store offset=0
    local.get $ctx
    local.get $saved8
    i64.store offset=8
    local.get $ctx
    local.get $saved16
    i64.store offset=16
    local.get $ctx
    i32.const 1
    i32.store8 offset=48
    local.get $frame
    i32.const 512
    i32.add
    global.set $g0)

  ;; ============================================================================
  ;; Custom Native Talents (5 branches, 15 nodes in slots 1..6, 20..21, 41..46, 89)
  ;; ============================================================================
  (func $f_world_draw_cached_talent_svg (type $t6) (param $inputAddress0 i32) (param $svg_ptr i32) (param $cache_base i32) (param $path_base i32)
    (local $frame i32) (local $address2 i32) (local $address3 i32) (local $address4 i32) (local $address5 i32) (local $address6 i32) (local $v7 i32) (local $address8 i32) (local $v9 i32) (local $v10 f32) (local $v11 f32) (local $v12 f32) (local $v13 f32) (local $v14 f32) (local $v15 f32) (local $v16 f32) (local $v17 f32) (local $v18 f32) (local $v19 f32) (local $v20 f32) (local $v21 f32) (local $v22 f32) (local $v23 f32) (local $v24 f32) (local $v25 f64) (local $v26 f64)
    global.get $g0
    i32.const 480
    i32.sub
    local.tee $frame
    global.set $g0
    local.get $cache_base
    i32.const 32
    i32.add
    i32.load8_u
    i32.eqz
    if $I0
      local.get $cache_base
      i32.const 21
      i32.add
      i64.const 0
      i64.store align=1
      local.get $cache_base
      i32.const 16
      i32.add
      i64.const 0
      i64.store align=4
      local.get $cache_base
      i32.const 8
      i32.add
      i64.const 0
      i64.store align=4
      local.get $cache_base
      i64.const 0
      i64.store align=4
      local.get $cache_base
      i32.const 32
      i32.add
      i32.const 1
      i32.store8
    end
    block $B1
      block $B2
        block $B3
          local.get $cache_base
          i32.const 12
          i32.add
          f32.load
          f32.const 0x1.9p+4 (;=25;)
          f32.add
          f32.abs
          f64.promote_f32
          f64.const 0x1.47ae147ae147bp-7 (;=0.01;)
          f64.gt
          br_if $B3
          local.get $cache_base
          i32.const 16
          i32.add
          f32.load
          f32.const 0x1.9p+4 (;=25;)
          f32.add
          f32.abs
          f64.promote_f32
          f64.const 0x1.47ae147ae147bp-7 (;=0.01;)
          f64.gt
          br_if $B3
          local.get $cache_base
          i32.const 20
          i32.add
          f32.load
          f32.const -0x1.9p+4 (;=-25;)
          f32.add
          f32.abs
          f64.promote_f32
          f64.const 0x1.47ae147ae147bp-7 (;=0.01;)
          f64.gt
          br_if $B3
          local.get $cache_base
          i32.const 24
          i32.add
          f32.load
          f32.const -0x1.9p+4 (;=-25;)
          f32.add
          f32.abs
          f64.promote_f32
          f64.const 0x1.47ae147ae147bp-7 (;=0.01;)
          f64.gt
          br_if $B3
          local.get $cache_base
          i32.const 28
          i32.add
          i32.load8_u
          local.set $address2
          local.get $address2
          block $B4 (result i32)
            i32.const 1
            i32.const 4649505
            i32.load8_u
            br_if $B4
            drop
            local.get $frame
            i32.const 0
            i32.store offset=32
            i32.const 4614591
            i32.const 303300
            local.get $frame
            i32.const 32
            i32.add
            call $f0000_emscripten_asm_const_int
            i32.eqz
            if $I5
              i32.const 4649505
              i32.load8_u
              br $B4
            end
            i32.const 4649505
            i32.const 1
            i32.store8
            i32.const 1
          end
          i32.const 1
          i32.and
          i32.eq
          br_if $B2
        end
        local.get $cache_base
        i32.const 20
        i32.add
        i64.const 4740038608911073280
        i64.store align=4
        local.get $cache_base
        i32.const 12
        i32.add
        i64.const -4483333425796218880
        i64.store align=4
        local.get $cache_base
        i32.const 28
        i32.add
        block $B6 (result i32)
          i32.const 1
          i32.const 4649505
          i32.load8_u
          br_if $B6
          drop
          local.get $frame
          i32.const 0
          i32.store offset=16
          i32.const 4614591
          i32.const 303300
          local.get $frame
          i32.const 16
          i32.add
          call $f0000_emscripten_asm_const_int
          i32.eqz
          if $I7
            i32.const 4649505
            i32.load8_u
            br $B6
          end
          i32.const 4649505
          i32.const 1
          i32.store8
          i32.const 1
        end
        i32.const 1
        i32.and
        i32.store8
        local.get $cache_base
        i32.load
        local.tee $address3
        if $I8
          local.get $cache_base
          i32.const 8
          i32.add
          i32.load
          local.tee $address2
          local.get $address3
          i32.const 240
          i32.mul
          i32.add
          local.set $address4
          loop $L9
            local.get $address2
            i32.load offset=228
            local.tee $address5
            i32.const -1
            i32.ne
            if $I10
              block $B11
                local.get $address2
                i32.load offset=200
                local.tee $address3
                if $I12
                  local.get $address3
                  local.get $address2
                  i32.load offset=196
                  i32.store offset=196
                  br $B11
                end
                i32.const 4648936
                i32.load
                local.get $address2
                i32.ne
                br_if $B11
                i32.const 4648936
                local.get $address2
                i32.load offset=196
                i32.store
              end
              local.get $address2
              i32.load offset=196
              local.tee $address6
              if $I13
                local.get $address6
                local.get $address3
                i32.store offset=200
              end
              local.get $address2
              i64.const 0
              i64.store offset=196 align=4
              local.get $address5
              call $f0409_canvas_releaseContext
              local.get $address2
              i32.const -1
              i32.store offset=228
              i32.const 4648932
              i32.const 4648932
              i32.load
              i32.const 1
              i32.sub
              i32.store
            end
            local.get $address2
            i32.load offset=196
            br_if $B1
            local.get $address2
            i32.load offset=200
            br_if $B1
            i32.const 4648936
            i32.load
            local.get $address2
            i32.eq
            br_if $B1
            local.get $address2
            i32.const 240
            i32.add
            local.tee $address2
            local.get $address4
            i32.ne
            br_if $L9
          end
        end
        local.get $cache_base
        i32.const 0
        i32.store
      end
      block $B14 (result f32)
        local.get $inputAddress0
        i32.load8_u offset=144
        i32.eqz
        if $I15
          local.get $inputAddress0
          f32.load offset=12
          local.set $v12
          local.get $inputAddress0
          f32.load offset=8
          local.set $v13
          local.get $inputAddress0
          f32.load offset=4
          local.set $v11
          local.get $inputAddress0
          f32.load
          br $B14
        end
        local.get $inputAddress0
        f32.load offset=100
        f32.const 0x0p+0 (;=0;)
        f32.mul
        local.tee $v11
        local.get $inputAddress0
        f32.load offset=84
        local.tee $v10
        local.get $inputAddress0
        f32.load offset=8
        local.tee $v13
        f32.mul
        local.get $inputAddress0
        f32.load offset=92
        local.tee $v16
        local.get $inputAddress0
        f32.load offset=12
        local.tee $v17
        f32.mul
        f32.add
        f32.add
        local.set $v12
        local.get $inputAddress0
        f32.load offset=96
        f32.const 0x0p+0 (;=0;)
        f32.mul
        local.tee $v14
        local.get $inputAddress0
        f32.load offset=80
        local.tee $v15
        local.get $v13
        f32.mul
        local.get $inputAddress0
        f32.load offset=88
        local.tee $v18
        local.get $v17
        f32.mul
        f32.add
        f32.add
        local.set $v13
        local.get $v11
        local.get $v10
        local.get $inputAddress0
        f32.load
        local.tee $v10
        f32.mul
        local.get $v16
        local.get $inputAddress0
        f32.load offset=4
        local.tee $v16
        f32.mul
        f32.add
        f32.add
        local.set $v11
        local.get $v14
        local.get $v15
        local.get $v10
        f32.mul
        local.get $v18
        local.get $v16
        f32.mul
        f32.add
        f32.add
      end
      local.set $v10
      block $B16
        local.get $cache_base
        i32.const 20
        i32.add
        f32.load
        local.get $cache_base
        i32.const 12
        i32.add
        f32.load
        f32.sub
        local.get $v13
        f32.abs
        local.tee $v13
        local.get $v11
        f32.abs
        local.tee $v11
        local.get $v11
        local.get $v13
        f32.lt
        select
        local.tee $v13
        local.get $v12
        f32.abs
        local.tee $v12
        local.get $v10
        f32.abs
        local.tee $v11
        local.get $v11
        local.get $v12
        f32.lt
        select
        local.tee $v12
        local.get $v12
        local.get $v13
        f32.lt
        select
        local.tee $v12
        f32.mul
        f32.const 0x1p-1 (;=0.5;)
        f32.lt
        br_if $B16
        local.get $v12
        local.get $cache_base
        i32.const 24
        i32.add
        f32.load
        local.get $cache_base
        i32.const 16
        i32.add
        f32.load
        f32.sub
        f32.mul
        f32.const 0x1p-1 (;=0.5;)
        f32.lt
        br_if $B16
        local.get $inputAddress0
        i32.load8_u offset=192
        local.set $v9
        local.get $cache_base
        i32.const 8
        i32.add
        i32.load
        local.tee $address4
        local.get $cache_base
        i32.load
        local.tee $v7
        i32.const 240
        i32.mul
        i32.add
        local.set $address6
        local.get $address4
        local.set $address2
        block $B17
          block $B18
            local.get $v7
            i32.eqz
            br_if $B18
            loop $L19
              local.get $address2
              i32.load offset=228
              i32.const -1
              i32.eq
              br_if $B18
              local.get $address2
              i32.const 240
              i32.add
              local.tee $address2
              local.get $address6
              i32.ne
              br_if $L19
            end
            local.get $address6
            local.set $address3
            br $B17
          end
          local.get $address2
          local.get $address6
          i32.eq
          if $I20
            local.get $address2
            local.set $address3
            br $B17
          end
          local.get $address6
          local.get $address2
          i32.const 240
          i32.add
          local.tee $address5
          i32.eq
          if $I21
            local.get $address2
            local.set $address3
            br $B17
          end
          local.get $address2
          local.set $address3
          loop $L22
            local.get $address2
            i32.load offset=468
            i32.const -1
            i32.ne
            if $I23
              local.get $address3
              local.get $address5
              i32.ne
              if $I24
                local.get $address3
                i32.load offset=228
                local.tee $v7
                i32.const -1
                i32.ne
                if $I25
                  block $B26
                    local.get $address3
                    i32.load offset=200
                    local.tee $address4
                    if $I27
                      local.get $address4
                      local.get $address3
                      i32.load offset=196
                      i32.store offset=196
                      br $B26
                    end
                    i32.const 4648936
                    i32.load
                    local.get $address3
                    i32.ne
                    br_if $B26
                    i32.const 4648936
                    local.get $address3
                    i32.load offset=196
                    i32.store
                  end
                  local.get $address3
                  i32.load offset=196
                  local.tee $address8
                  if $I28
                    local.get $address8
                    local.get $address4
                    i32.store offset=200
                  end
                  local.get $address3
                  i64.const 0
                  i64.store offset=196 align=4
                  local.get $v7
                  call $f0409_canvas_releaseContext
                  local.get $address3
                  i32.const -1
                  i32.store offset=228
                  i32.const 4648932
                  i32.const 4648932
                  i32.load
                  i32.const 1
                  i32.sub
                  i32.store
                end
                local.get $address3
                i32.load offset=196
                br_if $B1
                local.get $address3
                i32.load offset=200
                br_if $B1
                i32.const 4648936
                i32.load
                local.get $address3
                i32.eq
                br_if $B1
                local.get $address3
                local.get $address5
                call $f0485_moveCanvasState
              end
              local.get $address3
              local.get $address2
              i32.load8_u offset=476
              i32.store8 offset=236
              local.get $address3
              local.get $address2
              i32.load offset=472
              i32.store offset=232
              local.get $address3
              i32.const 240
              i32.add
              local.set $address3
            end
            local.get $address5
            local.tee $address2
            i32.const 240
            i32.add
            local.tee $address5
            local.get $address6
            i32.ne
            br_if $L22
          end
          local.get $cache_base
          i32.load
          local.set $v7
          local.get $cache_base
          i32.const 8
          i32.add
          i32.load
          local.set $address4
        end
        local.get $address3
        local.get $address4
        local.get $v7
        i32.const 240
        i32.mul
        i32.add
        local.tee $address6
        i32.ne
        if $I29
          local.get $address3
          local.set $address2
          loop $L30
            local.get $address2
            i32.load offset=228
            local.tee $v7
            i32.const -1
            i32.ne
            if $I31
              block $B32
                local.get $address2
                i32.load offset=200
                local.tee $address5
                if $I33
                  local.get $address5
                  local.get $address2
                  i32.load offset=196
                  i32.store offset=196
                  br $B32
                end
                i32.const 4648936
                i32.load
                local.get $address2
                i32.ne
                br_if $B32
                i32.const 4648936
                local.get $address2
                i32.load offset=196
                i32.store
              end
              local.get $address2
              i32.load offset=196
              local.tee $address8
              if $I34
                local.get $address8
                local.get $address5
                i32.store offset=200
              end
              local.get $address2
              i64.const 0
              i64.store offset=196 align=4
              local.get $v7
              call $f0409_canvas_releaseContext
              local.get $address2
              i32.const -1
              i32.store offset=228
              i32.const 4648932
              i32.const 4648932
              i32.load
              i32.const 1
              i32.sub
              i32.store
            end
            local.get $address2
            i32.load offset=196
            br_if $B1
            local.get $address2
            i32.load offset=200
            br_if $B1
            i32.const 4648936
            i32.load
            local.get $address2
            i32.eq
            br_if $B1
            local.get $address2
            i32.const 240
            i32.add
            local.tee $address2
            local.get $address6
            i32.ne
            br_if $L30
          end
        end
        i32.const 0
        local.set $address5
        local.get $cache_base
        local.get $address3
        local.get $address4
        i32.sub
        i32.const 240
        i32.div_s
        i32.store
        local.get $frame
        i64.const 0
        i64.store offset=272
        local.get $frame
        i64.const 4575657221408423936
        i64.store offset=264
        local.get $frame
        i32.const 0
        i32.store16 offset=300
        local.get $frame
        i64.const 4575657221408423936
        i64.store offset=344
        local.get $frame
        i64.const 0
        i64.store offset=328
        local.get $frame
        i64.const 4575657221408423936
        i64.store offset=320
        local.get $frame
        i64.const 1065353216
        i64.store offset=292 align=4
        local.get $frame
        i32.const 0
        i32.store8 offset=288
        local.get $frame
        i32.const 0
        i32.store offset=284
        local.get $frame
        i32.const 1
        i32.store8 offset=280
        local.get $frame
        i64.const 1065353216
        i64.store offset=256
        local.get $frame
        i64.const 0
        i64.store offset=248
        local.get $frame
        i64.const 4575657221408423936
        i64.store offset=240
        local.get $frame
        i64.const 1065353216
        i64.store offset=232
        local.get $frame
        i64.const 1065353216
        i64.store offset=336
        local.get $frame
        i64.const 1065353216
        i64.store offset=312
        local.get $frame
        i32.const 0
        i32.store16 offset=308
        local.get $frame
        i32.const 1092616192
        i32.store offset=304
        local.get $frame
        i64.const 0
        i64.store offset=360
        local.get $frame
        i64.const 0
        i64.store offset=352
        local.get $frame
        i32.const 256
        i32.store16 offset=420
        local.get $frame
        i32.const 0
        i32.store8 offset=388
        local.get $frame
        i32.const 1148846080
        i32.store offset=416
        local.get $frame
        i64.const -1
        i64.store offset=368
        local.get $frame
        i64.const 0
        i64.store offset=428 align=4
        local.get $frame
        i32.const 0
        i32.store8 offset=424
        local.get $frame
        i32.const 0
        i32.store8 offset=409
        local.get $frame
        i64.const 4607182418800017408
        i64.store offset=400
        local.get $frame
        i32.const 0
        i32.store offset=392
        local.get $frame
        i32.const 0
        i32.store8 offset=380
        local.get $frame
        i32.const 0
        i32.store8 offset=376
        call $f0375_readClock
        local.set $v25
        local.get $frame
        local.get $v9
        i32.store8 offset=468
        local.get $frame
        i64.const -4294967295
        i64.store offset=456
        local.get $frame
        i64.const 4294967296
        i64.store offset=448
        local.get $frame
        local.get $v25
        f64.store offset=440
        local.get $frame
        local.get $v12
        f32.store offset=464
        local.get $v12
        f64.promote_f32
        local.tee $v25
        f64.const 0x1.199999999999ap+0 (;=1.1;)
        f64.mul
        local.set $v26
        block $B35
          local.get $cache_base
          i32.load
          local.tee $address3
          if $I36
            local.get $cache_base
            i32.const 8
            i32.add
            i32.load
            local.tee $address2
            local.get $address3
            i32.const 240
            i32.mul
            i32.add
            local.set $address6
            local.get $v25
            f64.const 0x1.6db8bac710cb3p+0 (;=1.4286;)
            f64.mul
            f32.demote_f64
            local.set $v11
            local.get $v25
            f64.const 0x1.aaa64c2f837b5p-1 (;=0.8333;)
            f64.mul
            f32.demote_f64
            local.set $v10
            i32.const 0
            local.set $address4
            loop $L37
              block $B38
                local.get $address2
                i32.load8_u offset=236
                local.get $v9
                i32.ne
                br_if $B38
                local.get $address2
                f32.load offset=232
                local.tee $v13
                local.get $v10
                f32.lt
                br_if $B38
                local.get $v11
                local.get $v13
                f32.lt
                br_if $B38
                i32.const 2
                i32.const 1
                local.get $v26
                local.get $v13
                f64.promote_f32
                f64.ge
                select
                i32.const 0
                local.get $v12
                local.get $v13
                f32.le
                select
                local.set $address3
                block $B39
                  local.get $address4
                  i32.eqz
                  br_if $B39
                  local.get $address3
                  local.get $address5
                  i32.gt_s
                  br_if $B39
                  local.get $address3
                  local.get $address5
                  i32.ne
                  br_if $B38
                  local.get $v13
                  local.get $address4
                  f32.load offset=232
                  f32.gt
                  i32.eqz
                  br_if $B38
                end
                local.get $address2
                local.set $address4
                local.get $address3
                local.set $address5
              end
              local.get $address2
              i32.const 240
              i32.add
              local.tee $address2
              local.get $address6
              i32.ne
              br_if $L37
            end
            local.get $address4
            br_if $B35
          end
          local.get $cache_base
          i32.const 16
          i32.add
          f32.load
          local.set $v13
          local.get $cache_base
          i32.const 24
          i32.add
          f32.load
          local.set $v11
          local.get $frame
          local.get $v26
          f32.demote_f64
          local.tee $v12
          f32.store offset=464
          block $B40 (result i32)
            local.get $v11
            local.get $v13
            f32.sub
            local.get $v12
            f32.mul
            f32.ceil
            local.tee $v13
            f32.abs
            f32.const 0x1p+31 (;=2.14748e+09;)
            f32.lt
            if $I41
              local.get $v13
              i32.trunc_f32_s
              br $B40
            end
            i32.const -2147483648
          end
          local.tee $address2
          i32.const 1
          local.get $address2
          i32.const 1
          i32.gt_s
          select
          local.set $address3
          local.get $frame
          i32.const 232
          i32.add
          local.tee $address2
          block $B42 (result i32)
            local.get $cache_base
            i32.const 20
            i32.add
            f32.load
            local.get $cache_base
            i32.const 12
            i32.add
            f32.load
            f32.sub
            local.get $v12
            f32.mul
            f32.ceil
            local.tee $v12
            f32.abs
            f32.const 0x1p+31 (;=2.14748e+09;)
            f32.lt
            if $I43
              local.get $v12
              i32.trunc_f32_s
              br $B42
            end
            i32.const -2147483648
          end
          local.tee $address4
          i32.const 1
          local.get $address4
          i32.const 1
          i32.gt_s
          select
          local.get $address3
          call $f0446_recreateCanvas
          local.get $address2
          call $f0442_resetAndClearCanvas
          local.get $frame
          local.get $frame
          i32.load8_u offset=468
          i32.store8 offset=424
          local.get $frame
          i32.load offset=460
          call $f0408_canvas_save
          local.get $frame
          i32.const 40
          i32.add
          i32.const 4
          i32.or
          local.get $address2
          i32.const 184
          call $f0365_memcpy
          local.set $address3
          local.get $cache_base
          i32.const 12
          i32.add
          f32.load
          local.set $v10
          local.get $cache_base
          i32.const 16
          i32.add
          f32.load
          local.set $v13
          local.get $frame
          i32.const 255
          i32.store8 offset=14
          local.get $frame
          local.get $frame
          f32.load offset=252
          local.tee $v12
          local.get $frame
          f32.load offset=236
          local.tee $v11
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.tee $v16
          local.get $frame
          f32.load offset=244
          local.tee $v17
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.tee $v14
          f32.add
          f32.add
          local.tee $v15
          local.get $v12
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.tee $v18
          local.get $v11
          local.get $frame
          f32.load offset=464
          local.tee $v12
          f32.mul
          local.get $v14
          f32.add
          f32.add
          local.tee $v11
          local.get $v10
          f32.neg
          local.tee $v14
          f32.mul
          local.get $v13
          local.get $v18
          local.get $v16
          local.get $v12
          local.get $v17
          f32.mul
          f32.add
          f32.add
          local.tee $v10
          f32.mul
          f32.sub
          f32.add
          local.tee $v17
          local.get $v15
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.tee $v16
          local.get $v11
          local.get $v10
          f32.const 0x0p+0 (;=0;)
          f32.mul
          f32.add
          f32.add
          local.tee $v15
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.tee $v18
          local.get $v16
          local.get $v11
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.get $v10
          f32.add
          f32.add
          local.tee $v19
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.tee $v20
          f32.add
          f32.add
          f32.store offset=252
          local.get $frame
          i32.const 1
          i32.store8 offset=280
          local.get $frame
          i32.const 65535
          i32.store16 offset=12
          local.get $frame
          f32.load offset=248
          local.set $v11
          local.get $frame
          f32.load offset=232
          local.set $v10
          local.get $frame
          f32.load offset=240
          local.set $v16
          local.get $frame
          i32.const 65535
          i32.store16 offset=472
          local.get $frame
          i32.const 255
          i32.store8 offset=474
          local.get $frame
          local.get $v11
          local.get $v10
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.tee $v21
          local.get $v16
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.tee $v22
          f32.add
          f32.add
          local.tee $v23
          local.get $v11
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.tee $v24
          local.get $v10
          local.get $v12
          f32.mul
          local.get $v22
          f32.add
          f32.add
          local.tee $v11
          local.get $v14
          f32.mul
          local.get $v13
          local.get $v24
          local.get $v21
          local.get $v12
          local.get $v16
          f32.mul
          f32.add
          f32.add
          local.tee $v12
          f32.mul
          f32.sub
          f32.add
          local.tee $v13
          local.get $v23
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.tee $v10
          local.get $v11
          local.get $v12
          f32.const 0x0p+0 (;=0;)
          f32.mul
          f32.add
          f32.add
          local.tee $v16
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.tee $v14
          local.get $v10
          local.get $v11
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.get $v12
          f32.add
          f32.add
          local.tee $v12
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.tee $v11
          f32.add
          f32.add
          f32.store offset=248
          local.get $frame
          local.get $v17
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.tee $v10
          local.get $v18
          local.get $v19
          f32.const 0x1.9p+4 (;=25;)
          f32.mul
          f32.add
          f32.add
          f32.store offset=244
          local.get $frame
          local.get $v13
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.tee $v13
          local.get $v14
          local.get $v12
          f32.const 0x1.9p+4 (;=25;)
          f32.mul
          f32.add
          f32.add
          f32.store offset=240
          local.get $frame
          local.get $v10
          local.get $v15
          f32.const 0x1.9p+4 (;=25;)
          f32.mul
          local.get $v20
          f32.add
          f32.add
          f32.store offset=236
          local.get $frame
          local.get $v13
          local.get $v16
          f32.const 0x1.9p+4 (;=25;)
          f32.mul
          local.get $v11
          f32.add
          f32.add
          f32.store offset=232
          local.get $address2
          local.get $frame
          i32.const 12
          i32.add
          call $f0374_applyFillColor
          local.get $frame
          local.get $frame
          f32.load offset=252
          local.tee $v12
          local.get $frame
          f32.load offset=236
          local.tee $v13
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.tee $v11
          local.get $frame
          f32.load offset=244
          local.tee $v10
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.tee $v16
          f32.add
          f32.add
          local.tee $v17
          local.get $v12
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.tee $v14
          local.get $v13
          f32.const 0x1p-8 (;=0.00390625;)
          f32.mul
          local.get $v16
          f32.add
          f32.add
          local.tee $v12
          f32.const -0x1p+8 (;=-256;)
          f32.mul
          local.get $v14
          local.get $v11
          local.get $v10
          f32.const 0x1p-8 (;=0.00390625;)
          f32.mul
          f32.add
          f32.add
          local.tee $v13
          f32.const -0x1p+8 (;=-256;)
          f32.mul
          f32.add
          f32.add
          f32.store offset=252
          local.get $frame
          i32.const 1
          i32.store8 offset=280
          local.get $frame
          local.get $frame
          f32.load offset=248
          local.tee $v11
          local.get $frame
          f32.load offset=232
          local.tee $v10
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.tee $v16
          local.get $frame
          f32.load offset=240
          local.tee $v14
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.tee $v15
          f32.add
          f32.add
          local.tee $v18
          local.get $v11
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.tee $v19
          local.get $v10
          f32.const 0x1p-8 (;=0.00390625;)
          f32.mul
          local.get $v15
          f32.add
          f32.add
          local.tee $v11
          f32.const -0x1p+8 (;=-256;)
          f32.mul
          local.get $v19
          local.get $v16
          local.get $v14
          f32.const 0x1p-8 (;=0.00390625;)
          f32.mul
          f32.add
          f32.add
          local.tee $v10
          f32.const -0x1p+8 (;=-256;)
          f32.mul
          f32.add
          f32.add
          f32.store offset=248
          local.get $frame
          local.get $v17
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.tee $v16
          local.get $v12
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.get $v13
          f32.add
          f32.add
          f32.store offset=244
          local.get $frame
          local.get $v18
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.tee $v17
          local.get $v11
          f32.const 0x0p+0 (;=0;)
          f32.mul
          local.get $v10
          f32.add
          f32.add
          f32.store offset=240
          local.get $frame
          local.get $v16
          local.get $v12
          local.get $v13
          f32.const 0x0p+0 (;=0;)
          f32.mul
          f32.add
          f32.add
          f32.store offset=236
          local.get $frame
          local.get $v17
          local.get $v11
          local.get $v10
          f32.const 0x0p+0 (;=0;)
          f32.mul
          f32.add
          f32.add
          f32.store offset=232
          local.get $path_base
          i32.const 428
          i32.add
          i32.load8_u
          i32.eqz
          if $I44
            local.get $path_base
            local.get $svg_ptr
            call $f0410_parseSvgPath
            local.get $path_base
            i32.const 428
            i32.add
            i32.const 1
            i32.store8
          end
          local.get $path_base
          call $f0382_buildCanvasPath
          local.tee $address2
          i32.load
          i32.const -1
          i32.ne
          if $I45
            local.get $frame
            i32.const 232
            i32.add
            call $f0368_syncCanvasTransform
            local.get $frame
            i32.load offset=460
            local.get $address2
            i32.load
            local.get $path_base
            i32.const 388
            i32.add
            i32.load8_u
            i32.eqz
            call $f0385_canvas_fillPath
          end
          local.get $frame
          i32.const 232
          i32.add
          local.tee $address2
          local.get $address3
          i32.const 178
          call $f0365_memcpy
          drop
          local.get $frame
          i32.load offset=460
          call $f0376_canvas_beginPath
          local.get $frame
          i32.load offset=460
          call $f0406_canvas_restore
          local.get $cache_base
          local.get $address2
          call $f0532_appendCanvasRecord
          local.get $cache_base
          i32.const 8
          i32.add
          i32.load
          local.get $cache_base
          i32.load
          i32.const 240
          i32.mul
          i32.add
          i32.const 240
          i32.sub
          local.set $address4
          local.get $frame
          i32.load offset=460
          local.tee $address5
          i32.const -1
          i32.eq
          br_if $B35
          block $B46
            block $B47
              local.get $frame
              i32.load offset=432
              local.tee $address3
              if $I48
                local.get $address3
                local.get $frame
                i32.load offset=428
                i32.store offset=196
                br $B47
              end
              i32.const 4648936
              i32.load
              local.get $frame
              i32.const 232
              i32.add
              i32.ne
              br_if $B47
              i32.const 4648936
              local.get $frame
              i32.load offset=428
              local.tee $address2
              i32.store
              br $B46
            end
            local.get $frame
            i32.load offset=428
            local.set $address2
          end
          local.get $address2
          if $I49
            local.get $address2
            local.get $address3
            i32.store offset=200
          end
          local.get $frame
          i64.const 0
          i64.store offset=428 align=4
          local.get $address5
          call $f0409_canvas_releaseContext
          local.get $frame
          i32.const -1
          i32.store offset=460
          i32.const 4648932
          i32.const 4648932
          i32.load
          i32.const 1
          i32.sub
          i32.store
        end
        local.get $frame
        i32.load offset=428
        br_if $B1
        local.get $frame
        i32.load offset=432
        br_if $B1
        i32.const 4648936
        i32.load
        local.get $frame
        i32.const 232
        i32.add
        i32.eq
        br_if $B1
        local.get $cache_base
        i32.const 20
        i32.add
        f32.load
        local.set $v17
        local.get $cache_base
        i32.const 12
        i32.add
        f32.load
        local.set $v12
        local.get $address4
        f32.load offset=232
        local.set $v11
        local.get $cache_base
        i32.const 24
        i32.add
        f32.load
        local.set $v16
        local.get $cache_base
        i32.const 16
        i32.add
        f32.load
        local.set $v13
        local.get $frame
        local.get $inputAddress0
        i64.load offset=16
        i64.store offset=56
        local.get $frame
        local.get $inputAddress0
        i64.load offset=8
        i64.store offset=48
        local.get $frame
        local.get $inputAddress0
        i64.load
        i64.store offset=40
        local.get $inputAddress0
        i32.const 1
        i32.store8 offset=48
        local.get $inputAddress0
        local.get $inputAddress0
        f32.load offset=16
        local.tee $v10
        local.get $inputAddress0
        f32.load
        local.tee $v14
        f32.const 0x0p+0 (;=0;)
        f32.mul
        local.tee $v15
        local.get $inputAddress0
        f32.load offset=8
        local.tee $v18
        f32.const 0x0p+0 (;=0;)
        f32.mul
        local.tee $v19
        f32.add
        f32.add
        local.tee $v20
        f32.const 0x0p+0 (;=0;)
        f32.mul
        local.tee $v21
        local.get $v10
        f32.const 0x0p+0 (;=0;)
        f32.mul
        local.tee $v22
        local.get $v14
        local.get $v19
        f32.add
        f32.add
        local.tee $v10
        local.get $v22
        local.get $v15
        local.get $v18
        f32.add
        f32.add
        local.tee $v14
        f32.const 0x0p+0 (;=0;)
        f32.mul
        local.tee $v15
        f32.add
        f32.add
        f32.store
        local.get $inputAddress0
        local.get $v21
        local.get $v10
        f32.const -0x0p+0 (;=-0;)
        f32.mul
        local.get $v14
        f32.add
        f32.add
        f32.store offset=8
        local.get $inputAddress0
        local.get $v20
        local.get $v10
        f32.const 0x0p+0 (;=0;)
        f32.mul
        local.get $v15
        f32.add
        f32.add
        f32.store offset=16
        local.get $inputAddress0
        local.get $inputAddress0
        f32.load offset=20
        local.tee $v10
        local.get $inputAddress0
        f32.load offset=4
        local.tee $v14
        f32.const 0x0p+0 (;=0;)
        f32.mul
        local.tee $v15
        local.get $inputAddress0
        f32.load offset=12
        local.tee $v18
        f32.const 0x0p+0 (;=0;)
        f32.mul
        local.tee $v19
        f32.add
        f32.add
        local.tee $v20
        f32.const 0x0p+0 (;=0;)
        f32.mul
        local.tee $v21
        local.get $v10
        f32.const 0x0p+0 (;=0;)
        f32.mul
        local.tee $v22
        local.get $v14
        local.get $v19
        f32.add
        f32.add
        local.tee $v10
        local.get $v22
        local.get $v15
        local.get $v18
        f32.add
        f32.add
        local.tee $v14
        f32.const 0x0p+0 (;=0;)
        f32.mul
        local.tee $v15
        f32.add
        f32.add
        f32.store offset=4
        local.get $inputAddress0
        local.get $v21
        local.get $v10
        f32.const -0x0p+0 (;=-0;)
        f32.mul
        local.get $v14
        f32.add
        f32.add
        f32.store offset=12
        local.get $inputAddress0
        local.get $v20
        local.get $v10
        f32.const 0x0p+0 (;=0;)
        f32.mul
        local.get $v15
        f32.add
        f32.add
        f32.store offset=20
        local.get $inputAddress0
        i32.load8_u offset=177
        local.tee $address2
        if $I50
          local.get $inputAddress0
          i32.const 0
          i32.store8 offset=177
          local.get $inputAddress0
          i32.load offset=228
          i32.const 0
          call $f0431_canvas_setCompositeOperation
        end
        local.get $v11
        local.get $v16
        local.get $v13
        f32.sub
        local.tee $v10
        f32.mul
        local.set $v16
        local.get $v17
        local.get $v12
        f32.sub
        local.tee $v17
        local.get $v11
        f32.mul
        local.set $v11
        block $B51
          block $B52
            block $B53
              block $B54
                local.get $inputAddress0
                i32.load8_u offset=219
                if $I55
                  local.get $frame
                  i64.const 0
                  i64.store offset=272
                  local.get $frame
                  i64.const 4575657221408423936
                  i64.store offset=264
                  i32.const 0
                  local.set $address3
                  local.get $frame
                  i32.const 0
                  i32.store16 offset=300
                  local.get $frame
                  i64.const 4575657221408423936
                  i64.store offset=344
                  local.get $frame
                  i64.const 0
                  i64.store offset=328
                  local.get $frame
                  i64.const 4575657221408423936
                  i64.store offset=320
                  local.get $frame
                  i64.const 1065353216
                  i64.store offset=292 align=4
                  local.get $frame
                  i32.const 0
                  i32.store8 offset=288
                  local.get $frame
                  i32.const 0
                  i32.store offset=284
                  local.get $frame
                  i32.const 1
                  i32.store8 offset=280
                  local.get $frame
                  i64.const 1065353216
                  i64.store offset=256
                  local.get $frame
                  i64.const 0
                  i64.store offset=248
                  local.get $frame
                  i64.const 4575657221408423936
                  i64.store offset=240
                  local.get $frame
                  i64.const 1065353216
                  i64.store offset=232
                  local.get $frame
                  i64.const 1065353216
                  i64.store offset=336
                  local.get $frame
                  i64.const 1065353216
                  i64.store offset=312
                  local.get $frame
                  i32.const 0
                  i32.store16 offset=308
                  local.get $frame
                  i32.const 1092616192
                  i32.store offset=304
                  local.get $frame
                  i64.const 0
                  i64.store offset=360
                  local.get $frame
                  i64.const 0
                  i64.store offset=352
                  local.get $frame
                  i32.const 256
                  i32.store16 offset=420
                  local.get $frame
                  i32.const 0
                  i32.store8 offset=388
                  local.get $frame
                  i32.const -1082130432
                  i32.store offset=416
                  local.get $frame
                  i64.const -1
                  i64.store offset=368
                  local.get $frame
                  i64.const 0
                  i64.store offset=428 align=4
                  local.get $frame
                  i32.const 0
                  i32.store8 offset=424
                  local.get $frame
                  i32.const 0
                  i32.store8 offset=409
                  local.get $frame
                  i64.const 4607182418800017408
                  i64.store offset=400
                  local.get $frame
                  i32.const 0
                  i32.store offset=392
                  local.get $frame
                  i32.const 0
                  i32.store8 offset=380
                  local.get $frame
                  i32.const 0
                  i32.store8 offset=376
                  call $f0375_readClock
                  local.set $v25
                  local.get $frame
                  i64.const -4294967295
                  i64.store offset=456
                  local.get $frame
                  i64.const 4294967296
                  i64.store offset=448
                  local.get $frame
                  local.get $v25
                  f64.store offset=440
                  i32.const 0
                  local.set $address5
                  local.get $address4
                  i32.load offset=228
                  i32.const -1
                  i32.ne
                  if $I56
                    local.get $address4
                    i32.load offset=224
                    local.set $address5
                    local.get $address4
                    i32.load offset=220
                    local.set $address3
                  end
                  local.get $frame
                  i32.const 232
                  i32.add
                  local.tee $address6
                  local.get $address3
                  i32.const 1
                  local.get $address3
                  i32.const 1
                  i32.gt_s
                  select
                  local.get $address5
                  i32.const 1
                  local.get $address5
                  i32.const 1
                  i32.gt_s
                  select
                  call $f0446_recreateCanvas
                  local.get $address6
                  call $f0442_resetAndClearCanvas
                  local.get $address4
                  i32.load offset=228
                  i32.const -1
                  i32.ne
                  if $I57
                    local.get $frame
                    i32.const 232
                    i32.add
                    call $f0368_syncCanvasTransform
                    local.get $frame
                    i32.load offset=460
                    local.get $address4
                    i32.load offset=228
                    call $f0508_canvas_drawCanvas
                    local.get $address4
                    call $f0375_readClock
                    f64.store offset=208
                  end
                  local.get $frame
                  i32.load8_u offset=409
                  i32.const 2
                  i32.ne
                  if $I58
                    local.get $frame
                    i32.const 2
                    i32.store8 offset=409
                    local.get $frame
                    i32.load offset=460
                    i32.const 2
                    call $f0431_canvas_setCompositeOperation
                  end
                  local.get $frame
                  local.get $inputAddress0
                  i32.load8_u offset=219
                  local.tee $address4
                  f64.convert_i32_u
                  f64.const 0x1.fep+7 (;=255;)
                  f64.div
                  local.tee $v25
                  f64.const 0x1p+0 (;=1;)
                  f64.ne
                  if $I59 (result i32)
                    local.get $frame
                    f64.const 0x0p+0 (;=0;)
                    local.get $v25
                    local.get $frame
                    f64.load offset=400
                    f64.mul
                    local.tee $v25
                    f64.const 0x1p+0 (;=1;)
                    f64.min
                    local.get $v25
                    f64.const 0x0p+0 (;=0;)
                    f64.lt
                    select
                    local.tee $v25
                    f64.store offset=400
                    local.get $frame
                    i32.load offset=460
                    local.get $v25
                    f32.demote_f64
                    call $f0390_canvas_setGlobalAlpha
                    local.get $inputAddress0
                    i32.load8_u offset=219
                  else
                    local.get $address4
                  end
                  i32.const 255
                  i32.and
                  local.tee $address4
                  if $I60 (result i32)
                    block $B61 (result i32)
                      f64.const 0x1.fep+7 (;=255;)
                      local.get $address4
                      f64.convert_i32_u
                      f64.div
                      f32.demote_f64
                      local.tee $v14
                      local.get $inputAddress0
                      i32.load8_u offset=217
                      f32.convert_i32_u
                      f32.mul
                      local.tee $v15
                      f32.const 0x1.fep+7 (;=255;)
                      local.get $v15
                      f32.const 0x1.fep+7 (;=255;)
                      f32.lt
                      select
                      local.tee $v15
                      f32.const 0x1p+32 (;=4.29497e+09;)
                      f32.lt
                      local.get $v15
                      f32.const 0x0p+0 (;=0;)
                      f32.ge
                      i32.and
                      if $I62
                        local.get $v15
                        i32.trunc_f32_u
                        br $B61
                      end
                      i32.const 0
                    end
                    i32.const 8
                    i32.shl
                    block $B63 (result i32)
                      local.get $v14
                      local.get $inputAddress0
                      i32.load8_u offset=218
                      f32.convert_i32_u
                      f32.mul
                      local.tee $v15
                      f32.const 0x1.fep+7 (;=255;)
                      local.get $v15
                      f32.const 0x1.fep+7 (;=255;)
                      f32.lt
                      select
                      local.tee $v15
                      f32.const 0x1p+32 (;=4.29497e+09;)
                      f32.lt
                      local.get $v15
                      f32.const 0x0p+0 (;=0;)
                      f32.ge
                      i32.and
                      if $I64
                        local.get $v15
                        i32.trunc_f32_u
                        br $B63
                      end
                      i32.const 0
                    end
                    i32.const 16
                    i32.shl
                    i32.or
                    local.set $address4
                    block $B65 (result i32)
                      local.get $v14
                      local.get $inputAddress0
                      i32.load8_u offset=216
                      f32.convert_i32_u
                      f32.mul
                      local.tee $v14
                      f32.const 0x1.fep+7 (;=255;)
                      local.get $v14
                      f32.const 0x1.fep+7 (;=255;)
                      f32.lt
                      select
                      local.tee $v14
                      f32.const 0x1p+32 (;=4.29497e+09;)
                      f32.lt
                      local.get $v14
                      f32.const 0x0p+0 (;=0;)
                      f32.ge
                      i32.and
                      if $I66
                        local.get $v14
                        i32.trunc_f32_u
                        br $B65
                      end
                      i32.const 0
                    end
                    local.get $address4
                    i32.or
                  else
                    i32.const 0
                  end
                  local.tee $address4
                  i32.const 16
                  i32.shr_u
                  local.tee $address6
                  i32.store8 offset=10
                  local.get $frame
                  local.get $address4
                  i32.store16 offset=472
                  local.get $frame
                  local.get $address4
                  i32.store16 offset=8
                  local.get $frame
                  local.get $address6
                  i32.store8 offset=474
                  local.get $frame
                  i32.const 232
                  i32.add
                  local.tee $address4
                  local.get $frame
                  i32.const 8
                  i32.add
                  call $f0374_applyFillColor
                  local.get $address4
                  call $f0368_syncCanvasTransform
                  local.get $frame
                  i32.load offset=460
                  f32.const 0x0p+0 (;=0;)
                  f32.const 0x0p+0 (;=0;)
                  local.get $address3
                  f32.convert_i32_s
                  local.get $address5
                  f32.convert_i32_s
                  call $f0430_canvas_fillRect
                  local.get $frame
                  i32.load offset=460
                  i32.const -1
                  i32.eq
                  br_if $B52
                  local.get $inputAddress0
                  call $f0368_syncCanvasTransform
                  local.get $inputAddress0
                  i32.load offset=228
                  local.get $frame
                  i32.load offset=460
                  f32.const 0x0p+0 (;=0;)
                  f32.const 0x0p+0 (;=0;)
                  local.get $v11
                  local.get $v16
                  local.get $v12
                  local.get $v13
                  local.get $v17
                  local.get $v10
                  call $f0455_canvas_drawCanvasRegion
                  local.get $frame
                  call $f0375_readClock
                  f64.store offset=440
                  local.get $frame
                  i32.load offset=460
                  local.tee $address5
                  i32.const -1
                  i32.eq
                  br_if $B52
                  local.get $frame
                  i32.load offset=432
                  local.tee $address4
                  if $I67
                    local.get $address4
                    local.get $frame
                    i32.load offset=428
                    i32.store offset=196
                    br $B54
                  end
                  i32.const 4648936
                  i32.load
                  local.get $frame
                  i32.const 232
                  i32.add
                  i32.ne
                  br_if $B54
                  i32.const 4648936
                  local.get $frame
                  i32.load offset=428
                  local.tee $address3
                  i32.store
                  br $B53
                end
                local.get $address4
                i32.load offset=228
                i32.const -1
                i32.eq
                br_if $B51
                local.get $inputAddress0
                call $f0368_syncCanvasTransform
                local.get $inputAddress0
                i32.load offset=228
                local.get $address4
                i32.load offset=228
                f32.const 0x0p+0 (;=0;)
                f32.const 0x0p+0 (;=0;)
                local.get $v11
                local.get $v16
                local.get $v12
                local.get $v13
                local.get $v17
                local.get $v10
                call $f0455_canvas_drawCanvasRegion
                local.get $address4
                call $f0375_readClock
                f64.store offset=208
                br $B51
              end
              local.get $frame
              i32.load offset=428
              local.set $address3
            end
            local.get $address3
            if $I68
              local.get $address3
              local.get $address4
              i32.store offset=200
            end
            local.get $frame
            i64.const 0
            i64.store offset=428 align=4
            local.get $address5
            call $f0409_canvas_releaseContext
            local.get $frame
            i32.const -1
            i32.store offset=460
            i32.const 4648932
            i32.const 4648932
            i32.load
            i32.const 1
            i32.sub
            i32.store
          end
          local.get $frame
          i32.load offset=428
          br_if $B1
          local.get $frame
          i32.load offset=432
          br_if $B1
          i32.const 4648936
          i32.load
          local.get $frame
          i32.const 232
          i32.add
          i32.eq
          br_if $B1
        end
        local.get $address2
        local.get $inputAddress0
        i32.load8_u offset=177
        i32.ne
        if $I69
          local.get $inputAddress0
          local.get $address2
          i32.store8 offset=177
          local.get $inputAddress0
          i32.load offset=228
          local.get $address2
          call $f0431_canvas_setCompositeOperation
        end
        local.get $inputAddress0
        local.get $frame
        i64.load offset=40
        i64.store
        local.get $inputAddress0
        local.get $frame
        i64.load offset=56
        i64.store offset=16
        local.get $inputAddress0
        local.get $frame
        i64.load offset=48
        i64.store offset=8
        local.get $inputAddress0
        i32.const 1
        i32.store8 offset=48
      end
      local.get $frame
      i32.const 480
      i32.add
      global.set $g0
      return
    end
    call $f0001_abort
    unreachable)
  (func $f_world_draw_talent_swiftness (type $t1) (param $ctx i32)
    local.get $ctx
    i32.const 11833313
    i32.const 11830592
    i32.const 11830656
    call $f_world_draw_cached_talent_svg)
  (func $f_world_draw_talent_immovable (type $t1) (param $ctx i32)
    local.get $ctx
    i32.const 11833531
    i32.const 11831104
    i32.const 11831168
    call $f_world_draw_cached_talent_svg)
  (func $f_world_draw_talent_wisdom (type $t1) (param $ctx i32)
    local.get $ctx
    i32.const 11834043
    i32.const 11831616
    i32.const 11831680
    call $f_world_draw_cached_talent_svg)
  (func $f_world_draw_talent_craftsmanship (type $t1) (param $ctx i32)
    local.get $ctx
    i32.const 11834529
    i32.const 11832128
    i32.const 11832192
    call $f_world_draw_cached_talent_svg)
  (func $f_world_draw_talent_vampirism (type $t1) (param $ctx i32)
    local.get $ctx
    i32.const 11834965
    i32.const 11832640
    i32.const 11832704
    call $f_world_draw_cached_talent_svg)
  (func $f_world_patch_custom_talents_i18n (type $t11)
    (local $idx i32) (local $desc i32) (local $entry i32)
    (local $old_ptr i32) (local $old_len i32) (local $app_ptr i32) (local $app_len i32)
    (local $new_len i32) (local $new_ptr i32)
    i32.const 0
    local.set $idx
    block $done
      loop $next_lang
        local.get $idx
        i32.const 7
        i32.ge_u
        br_if $done
        i32.const 11830016
        local.get $idx
        i32.const 12
        i32.mul
        i32.add
        local.tee $desc
        i32.load offset=0
        i32.const 16
        i32.mul
        i32.const 4418320
        i32.add
        local.tee $entry
        i32.load offset=8
        local.set $old_ptr
        local.get $entry
        i32.load offset=12
        local.set $old_len
        local.get $desc
        i32.load offset=4
        local.set $app_ptr
        local.get $desc
        i32.load offset=8
        local.set $app_len
        local.get $old_ptr
        i32.const 0
        i32.ne
        local.get $app_len
        i32.const 0
        i32.ne
        i32.and
        if $do_append
          local.get $old_len
          local.get $app_len
          i32.add
          local.tee $new_len
          call $f0369_malloc
          local.tee $new_ptr
          i32.const 0
          i32.ne
          if $alloc_ok
            local.get $new_ptr
            local.get $old_ptr
            local.get $old_len
            call $f0365_memcpy
            drop
            local.get $new_ptr
            local.get $old_len
            i32.add
            local.get $app_ptr
            local.get $app_len
            call $f0365_memcpy
            drop
            local.get $entry
            local.get $new_ptr
            i32.store offset=8
            local.get $entry
            local.get $new_len
            i32.store offset=12
          end
        end
        local.get $idx
        i32.const 1
        i32.add
        local.set $idx
        br $next_lang
      end
    end)
  (func $f_world_init_custom_talents (type $t11)
    (local $i i32) (local $slot i32) (local $desc i32) (local $dep i32) (local $gx f32)
    ;; 1) Shift all currently enabled native talents right by +2.0 (and Poison x>=27 by +3.0 total)
    ;;    so Swiftness sits cleanly at x=0..1 (preserving min_x=0.0) and Craftsmanship sits in open col 29 next to Luck.
    i32.const 1
    local.set $i
    block $shift_done
      loop $shift_loop
        local.get $i
        i32.const 112
        i32.ge_u
        br_if $shift_done
        local.get $i
        i32.const 56
        i32.mul
        i32.const 5709364
        i32.add
        local.tee $slot
        i32.load8_u offset=12
        if $is_enabled
          local.get $slot
          f32.load offset=20
          local.tee $gx
          f32.const 27.0
          f32.ge
          if $is_poison
            local.get $slot
            local.get $gx
            f32.const 3.0
            f32.add
            f32.store offset=20
          else
            local.get $slot
            local.get $gx
            f32.const 2.0
            f32.add
            f32.store offset=20
          end
        end
        local.get $i
        i32.const 1
        i32.add
        local.set $i
        br $shift_loop
      end
    end
    ;; 2) Populate all 15 custom talent slots from static table at 11830112
    i32.const 0
    local.set $i
    block $init_done
      loop $init_loop
        local.get $i
        i32.const 15
        i32.ge_u
        br_if $init_done
        i32.const 11830112
        local.get $i
        i32.const 32
        i32.mul
        i32.add
        local.tee $desc
        i32.load offset=0
        i32.const 56
        i32.mul
        i32.const 5709364
        i32.add
        local.set $slot
        ;; +0 sid_ptr
        local.get $slot
        local.get $desc
        i32.load offset=4
        i32.store offset=0
        ;; +4 id
        local.get $slot
        local.get $desc
        i32.load offset=0
        i32.store8 offset=4
        ;; +8 tooltip formatter = NULL (renders Talents/<sid>/Description directly)
        local.get $slot
        i32.const 0
        i32.store offset=8
        ;; +12 enabled = 1
        local.get $slot
        i32.const 1
        i32.store8 offset=12
        ;; +16 cost
        local.get $slot
        local.get $desc
        i32.load offset=8
        i32.store offset=16
        ;; +20 grid_x, +24 grid_y
        local.get $slot
        local.get $desc
        f32.load offset=12
        f32.store offset=20
        local.get $slot
        local.get $desc
        f32.load offset=16
        f32.store offset=24
        ;; +28..+32 deps (clear 4 bytes, then set dep_count & dep_id if dep > 0)
        local.get $slot
        i32.const 0
        i32.store offset=28
        local.get $slot
        i32.const 0
        i32.store8 offset=32
        local.get $desc
        i32.load offset=20
        local.tee $dep
        if $has_dep
          local.get $slot
          i32.const 1
          i32.store8 offset=28
          local.get $slot
          local.get $dep
          i32.store8 offset=29
        end
        ;; +33 rarity
        local.get $slot
        local.get $desc
        i32.load offset=24
        i32.store8 offset=33
        ;; +36 icon_fn_idx
        local.get $slot
        local.get $desc
        i32.load offset=28
        i32.store offset=36
        ;; +40..+55 dynamic vector fields strictly zeroed
        local.get $slot
        i64.const 0
        i64.store offset=40 align=4
        local.get $slot
        i64.const 0
        i64.store offset=48 align=4
        local.get $i
        i32.const 1
        i32.add
        local.set $i
        br $init_loop
      end
    end)
