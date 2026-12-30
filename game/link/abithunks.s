.text
.globl __lom_abi_00177e8d5d
.p2align 2
__lom_abi_00177e8d5d:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x0, x9
  b __Z14city_tu_452a50i
.globl __lom_abi_019bbf01be
.p2align 2
__lom_abi_019bbf01be:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x0, x9
  b __Z23army_send_rally_commandi
.globl __lom_abi_02b47165f3
.p2align 2
__lom_abi_02b47165f3:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x2
  mov x10, xzr
  bfi x10, x16, #0, #64
  mov x16, x3
  mov x11, xzr
  bfi x11, x16, #0, #64
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __Z23spell_send_magic_attackP6EntityS0_Pi
.globl __lom_abi_0381159ccf
.p2align 2
__lom_abi_0381159ccf:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z22net_xfer_cancel_484030Pc
.globl __lom_abi_0395bf53a9
.p2align 2
__lom_abi_0395bf53a9:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z14army_tu_41c510P3Msg
.globl __lom_abi_069fe4eded
.p2align 2
__lom_abi_069fe4eded:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __Z27send_paint_elevation_packetiii
.globl __lom_abi_07cf660aaf
.p2align 2
__lom_abi_07cf660aaf:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z14city_tu_451e10Pi
.globl __lom_abi_0ceb2ef21c
.p2align 2
__lom_abi_0ceb2ef21c:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z9g7_4b6900Pci
.globl __lom_abi_0f6362ef69
.p2align 2
__lom_abi_0f6362ef69:
  .cfi_startproc
  stp x29, x30, [sp, #-32]!
  .cfi_def_cfa_offset 32
  .cfi_offset 30, -24
  .cfi_offset 29, -32
  mov x29, sp
  str x1, [sp, #16]
  bl __ZN1T18army_helper_pair_bEv
  ldr x16, [x29, #16]
  str x0, [x16, #0]
  mov x0, x16
  mov sp, x29
  ldp x29, x30, [sp], #32
  .cfi_def_cfa_offset 0
  .cfi_restore 30
  .cfi_restore 29
  ret
  .cfi_endproc
.globl __lom_abi_0f77d1c84e
.p2align 2
__lom_abi_0f77d1c84e:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z22player_send_set_leaderii
.globl __lom_abi_1120528526
.p2align 2
__lom_abi_1120528526:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x2
  mov x10, xzr
  bfi x10, x16, #0, #64
  mov x0, x9
  mov x1, x10
  b __Z25army_command_aimed_attackP6EntityS0_
.globl __lom_abi_119ccd6d43
.p2align 2
__lom_abi_119ccd6d43:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z29army_find_best_enemy_by_scoreP6Entityii
.globl __lom_abi_12e41b724d
.p2align 2
__lom_abi_12e41b724d:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __Z19net_format_checksumPcii
.globl __lom_abi_18f62d0dd8
.p2align 2
__lom_abi_18f62d0dd8:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z18net_xfer_file_pathcs
.globl __lom_abi_199bae6d5a
.p2align 2
__lom_abi_199bae6d5a:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z22net_apply_rects_4b94f0Pi
.globl __lom_abi_1a3c571103
.p2align 2
__lom_abi_1a3c571103:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z16tri_scale_46a150P5E1Tri
.globl __lom_abi_1c91550b59
.p2align 2
__lom_abi_1c91550b59:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z10g12_530440P7G12Un48
.globl __lom_abi_1f22043e35
.p2align 2
__lom_abi_1f22043e35:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z19player_densest_armyii
.globl __lom_abi_2095f54c5c
.p2align 2
__lom_abi_2095f54c5c:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z19art_vm_query_429620Pi
.globl __lom_abi_249b687240
.p2align 2
__lom_abi_249b687240:
  .cfi_startproc
  stp x29, x30, [sp, #-16]!
  .cfi_def_cfa_offset 16
  .cfi_offset 30, -8
  .cfi_offset 29, -16
  mov x29, sp
  mov x16, x0
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x1, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x2, #0, #32
  bfi x10, x16, #32, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  ubfx x16, x4, #0, #32
  bfi x11, x16, #32, #32
  ubfx x16, x5, #0, #32
  mov x12, xzr
  bfi x12, x16, #0, #32
  ubfx x16, x6, #0, #32
  bfi x12, x16, #32, #32
  ubfx x16, x7, #0, #32
  mov x13, xzr
  bfi x13, x16, #0, #32
  ldr w16, [x29, #16]
  bfi x13, x16, #32, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  mov x3, x12
  mov x4, x13
  bl __ZN5G11Gr38map_view_count_visible_tiles_two_rectsE5G11RcS0_
  mov sp, x29
  ldp x29, x30, [sp], #16
  .cfi_def_cfa_offset 0
  .cfi_restore 30
  .cfi_restore 29
  ret
  .cfi_endproc
.globl __lom_abi_2581147b3d
.p2align 2
__lom_abi_2581147b3d:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z17merge_ents_4c2c80Pi
.globl __lom_abi_26f332f4dd
.p2align 2
__lom_abi_26f332f4dd:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x2
  mov x10, xzr
  bfi x10, x16, #0, #64
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __Z20combat_pair_entitiesP6G3FEntS0_i
.globl __lom_abi_2796fd9741
.p2align 2
__lom_abi_2796fd9741:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z21army_set_stealth_modeii
.globl __lom_abi_2884fdc2c8
.p2align 2
__lom_abi_2884fdc2c8:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __Z30send_set_unit_commander_packetiii
.globl __lom_abi_2a35626292
.p2align 2
__lom_abi_2a35626292:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z24army_find_adjacent_enemyP6Entityi
.globl __lom_abi_2b12a9cf15
.p2align 2
__lom_abi_2b12a9cf15:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z16kind_code_472df0ii
.globl __lom_abi_2b305c973d
.p2align 2
__lom_abi_2b305c973d:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z21callback_message_sendP13G1CBody4111d0i
.globl __lom_abi_2c87786065
.p2align 2
__lom_abi_2c87786065:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x0, x9
  b __Z7f4e72b0i
.globl __lom_abi_2d401e6f92
.p2align 2
__lom_abi_2d401e6f92:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z11post_51bd20l
.globl __lom_abi_2de1978680
.p2align 2
__lom_abi_2de1978680:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z7f4ecdd0Pi
.globl __lom_abi_2ef2617d1c
.p2align 2
__lom_abi_2ef2617d1c:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x0, x9
  b __Z20army_count_attackersi
.globl __lom_abi_2fdea08a8a
.p2align 2
__lom_abi_2fdea08a8a:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x0, x9
  b __Z7f4e7250i
.globl __lom_abi_3017e1425d
.p2align 2
__lom_abi_3017e1425d:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z20army_command_move_toii
.globl __lom_abi_3524a67f57
.p2align 2
__lom_abi_3524a67f57:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x0, x9
  b __Z28net_post_just_entered_packeti
.globl __lom_abi_3535daa0f9
.p2align 2
__lom_abi_3535daa0f9:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x2
  mov x10, xzr
  bfi x10, x16, #0, #64
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __Z26net_checksum_scenario_filePiS_i
.globl __lom_abi_373a9ab7f1
.p2align 2
__lom_abi_373a9ab7f1:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z21army_reenter_buildingPi
.globl __lom_abi_389f3b477a
.p2align 2
__lom_abi_389f3b477a:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z21net_send_destroy_cityP6Entity
.globl __lom_abi_3a429172ae
.p2align 2
__lom_abi_3a429172ae:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z25army_command_set_move_argP6Entitys
.globl __lom_abi_3a83ddc5e4
.p2align 2
__lom_abi_3a83ddc5e4:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z14army_tu_4223b0ii
.globl __lom_abi_3aa309eb61
.p2align 2
__lom_abi_3aa309eb61:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z24army_command_safe_attackii
.globl __lom_abi_3b6cc89ddb
.p2align 2
__lom_abi_3b6cc89ddb:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x2
  mov x10, xzr
  bfi x10, x16, #0, #64
  mov x0, x9
  mov x1, x10
  b __Z21army_command_spit_webP6G1BEntS0_
.globl __lom_abi_3d8556b8aa
.p2align 2
__lom_abi_3d8556b8aa:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z22net_send_command_batchPi
.globl __lom_abi_3dd1fd7763
.p2align 2
__lom_abi_3dd1fd7763:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z33net_send_transform_to_unique_unitii
.globl __lom_abi_3dfa333beb
.p2align 2
__lom_abi_3dfa333beb:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __Z29send_switch_commanders_packetiii
.globl __lom_abi_3f1e1d6a89
.p2align 2
__lom_abi_3f1e1d6a89:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x16, x3
  mov x11, xzr
  bfi x11, x16, #0, #64
  mov x16, x4
  mov x12, xzr
  bfi x12, x16, #0, #64
  mov x16, x5
  mov x13, xzr
  bfi x13, x16, #0, #64
  mov x0, x9
  mov x1, x10
  mov x2, x11
  mov x3, x12
  mov x4, x13
  b __Z24army_count_neighbours_atP6EntityiPiS1_S1_
.globl __lom_abi_4151f57876
.p2align 2
__lom_abi_4151f57876:
  .cfi_startproc
  stp x29, x30, [sp, #-32]!
  .cfi_def_cfa_offset 32
  .cfi_offset 30, -24
  .cfi_offset 29, -32
  mov x29, sp
  str x1, [sp, #16]
  bl __ZN11J1Wnd47154015widget_get_rectEv
  ldr x16, [x29, #16]
  str x0, [x16, #0]
  str x1, [x16, #8]
  mov x0, x16
  mov sp, x29
  ldp x29, x30, [sp], #32
  .cfi_def_cfa_offset 0
  .cfi_restore 30
  .cfi_restore 29
  ret
  .cfi_endproc
.globl __lom_abi_42de08f99b
.p2align 2
__lom_abi_42de08f99b:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x2
  mov x10, xzr
  bfi x10, x16, #0, #64
  mov x0, x9
  mov x1, x10
  b __Z8col_distPhS_
.globl __lom_abi_434b0099f0
.p2align 2
__lom_abi_434b0099f0:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x0, x9
  b __Z23army_is_damaging_targeti
.globl __lom_abi_4593665327
.p2align 2
__lom_abi_4593665327:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z14army_tu_41cad0P3Msg
.globl __lom_abi_4608f0f1eb
.p2align 2
__lom_abi_4608f0f1eb:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  ubfx x16, x4, #0, #32
  mov x12, xzr
  bfi x12, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  mov x3, x12
  b __Z20send_add_unit_packetiiii
.globl __lom_abi_46b07aee77
.p2align 2
__lom_abi_46b07aee77:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z17post_pkt_b_5278d0ii
.globl __lom_abi_478e9244e2
.p2align 2
__lom_abi_478e9244e2:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z10g12_530470Pi
.globl __lom_abi_4940f66b71
.p2align 2
__lom_abi_4940f66b71:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x2
  mov x10, xzr
  bfi x10, x16, #0, #64
  mov x0, x9
  mov x1, x10
  b __Z24army_command_cast_breathP6G1BEntS0_
.globl __lom_abi_49c0969919
.p2align 2
__lom_abi_49c0969919:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z14army_anim_sendii
.globl __lom_abi_4adae6eae8
.p2align 2
__lom_abi_4adae6eae8:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z29army_get_nearest_enemy_at_locii
.globl __lom_abi_4b28ff7324
.p2align 2
__lom_abi_4b28ff7324:
  ubfx x16, x0, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x1, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x12, xzr
  bfi x12, x16, #0, #32
  ubfx x16, x4, #0, #32
  mov x13, xzr
  bfi x13, x16, #0, #32
  fmov w16, s0
  mov x14, xzr
  bfi x14, x16, #0, #32
  fmov w16, s1
  mov x15, xzr
  bfi x15, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  mov x3, x12
  mov x4, x13
  mov x5, x14
  mov x6, x15
  b __Z15follower_createiiiiiii
.globl __lom_abi_4bcc13169c
.p2align 2
__lom_abi_4bcc13169c:
  mov x16, x0
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x1
  mov x10, xzr
  bfi x10, x16, #0, #64
  mov x0, x9
  mov x2, x10
  b __Z19script_set_path_55cP10GameScriptiPKc
.globl __lom_abi_4bd20b041b
.p2align 2
__lom_abi_4bd20b041b:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  ubfx x16, x4, #0, #32
  mov x12, xzr
  bfi x12, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  mov x3, x12
  b __Z24net_send_add_sprite_unitiiii
.globl __lom_abi_4bd57d0579
.p2align 2
__lom_abi_4bd57d0579:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x2
  mov x10, xzr
  bfi x10, x16, #0, #64
  mov x0, x9
  mov x1, x10
  b __Z20army_cmd_join_404ee0P6EntityS0_
.globl __lom_abi_4c2d962dc9
.p2align 2
__lom_abi_4c2d962dc9:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x2
  mov x10, xzr
  bfi x10, x16, #0, #64
  mov x16, x3
  mov x11, xzr
  bfi x11, x16, #0, #64
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __Z17save_header_writePvPcS0_
.globl __lom_abi_4ead7cf396
.p2align 2
__lom_abi_4ead7cf396:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z25net_apply_stolen_resourcePi
.globl __lom_abi_4fc9e91e01
.p2align 2
__lom_abi_4fc9e91e01:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z18army_helper_4b0350PP5Obj40i
.globl __lom_abi_50c1d43571
.p2align 2
__lom_abi_50c1d43571:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z22champion_brain_receiveP13G1CBody40f0b0
.globl __lom_abi_513bd4c8f5
.p2align 2
__lom_abi_513bd4c8f5:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z23send_move_packet_packedP8G5NibPkt
.globl __lom_abi_517baa43f1
.p2align 2
__lom_abi_517baa43f1:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x0, x9
  b __Z23spell_tbl_lookup_4550e0i
.globl __lom_abi_5317584aaf
.p2align 2
__lom_abi_5317584aaf:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  ubfx x16, x4, #0, #32
  mov x12, xzr
  bfi x12, x16, #0, #32
  ubfx x16, x5, #0, #32
  mov x13, xzr
  bfi x13, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  mov x3, x12
  mov x4, x13
  b __Z23army_send_thief_messageiiiii
.globl __lom_abi_544b12f89a
.p2align 2
__lom_abi_544b12f89a:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z19tile_variant_500e00ii
.globl __lom_abi_5543ad6b46
.p2align 2
__lom_abi_5543ad6b46:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z25art_toggle_checked_429810P4G1DQ
.globl __lom_abi_562d3163f7
.p2align 2
__lom_abi_562d3163f7:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x16, x3
  mov x11, xzr
  bfi x11, x16, #0, #64
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __Z21net_send_add_buildingiiP7B43c480
.globl __lom_abi_56bb3e3c86
.p2align 2
__lom_abi_56bb3e3c86:
  mov x16, x0
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x1, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  ubfx x16, x3, #0, #32
  fmov s16, w16
  mov x0, x9
  mov x1, x10
  mov x2, x11
  fmov s0, s16
  b __ZN7M4a59d017map_set_elevationEiif
.globl __lom_abi_57b0ed6373
.p2align 2
__lom_abi_57b0ed6373:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z19champion_brain_sendP13G1CBody40f070
.globl __lom_abi_5caeae35dc
.p2align 2
__lom_abi_5caeae35dc:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x2
  mov x10, xzr
  bfi x10, x16, #0, #64
  mov x16, x3
  mov x11, xzr
  bfi x11, x16, #0, #64
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __Z15lerp_cmp_51b2d0P4D5PtS0_S0_
.globl __lom_abi_5d34fee274
.p2align 2
__lom_abi_5d34fee274:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z14army_tu_41ea80P3Msg
.globl __lom_abi_5d70b90227
.p2align 2
__lom_abi_5d70b90227:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __Z24send_switch_units_packetiii
.globl __lom_abi_5db4ed0068
.p2align 2
__lom_abi_5db4ed0068:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z14army_tu_41e1b0ii
.globl __lom_abi_5db8e17b0e
.p2align 2
__lom_abi_5db8e17b0e:
  mov x16, x0
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x1, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x2, #0, #32
  fmov s16, w16
  fmov s17, s0
  mov x0, x9
  mov x1, x10
  fmov s0, s16
  fmov s1, s17
  b __ZN7M4a620019map_paint_elevationEiff
.globl __lom_abi_608d2e7b15
.p2align 2
__lom_abi_608d2e7b15:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x16, x3
  mov x11, xzr
  bfi x11, x16, #0, #64
  mov x16, x4
  mov x12, xzr
  bfi x12, x16, #0, #64
  mov x0, x9
  mov x1, x10
  mov x2, x11
  mov x3, x12
  b __Z26unit_type_eval_level_rangeiiPiPj
.globl __lom_abi_62938ccd82
.p2align 2
__lom_abi_62938ccd82:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z27net_apply_leader_assignmentPi
.globl __lom_abi_63daab13a4
.p2align 2
__lom_abi_63daab13a4:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x1, #32, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  ubfx x16, x2, #32, #32
  mov x12, xzr
  bfi x12, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  mov x3, x12
  b __Z10com_5192b0iiii
.globl __lom_abi_6536c3652c
.p2align 2
__lom_abi_6536c3652c:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __Z21net_post_pkt61_483fe0ccc
.globl __lom_abi_65d8558cfc
.p2align 2
__lom_abi_65d8558cfc:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z9pk_47c570Pii
.globl __lom_abi_670e16d25c
.p2align 2
__lom_abi_670e16d25c:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z23tn_unit_sum_mask_4be000ij
.globl __lom_abi_676b3820ba
.p2align 2
__lom_abi_676b3820ba:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z11post_51bd00l
.globl __lom_abi_6863da043e
.p2align 2
__lom_abi_6863da043e:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __Z24army_post_packet2_4076f0iii
.globl __lom_abi_687112a05a
.p2align 2
__lom_abi_687112a05a:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x2
  mov x10, xzr
  bfi x10, x16, #0, #64
  mov x16, x3
  mov x11, xzr
  bfi x11, x16, #0, #64
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __Z22army_find_unit_by_namePKcPPcPi
.globl __lom_abi_690d9573c1
.p2align 2
__lom_abi_690d9573c1:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __Z31net_send_set_city_building_dataiii
.globl __lom_abi_6b70fe27e7
.p2align 2
__lom_abi_6b70fe27e7:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z23army_equip_by_id_427610Pi
.globl __lom_abi_6c8de14c42
.p2align 2
__lom_abi_6c8de14c42:
  mov x16, x0
  mov x9, xzr
  bfi x9, x16, #0, #64
  fmov w16, s0
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __ZN5G3DLt20light_set_all_469f00Ei
.globl __lom_abi_6cb05caf9a
.p2align 2
__lom_abi_6cb05caf9a:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z19net_xfer_set_4843b0Pi
.globl __lom_abi_6eb0af9200
.p2align 2
__lom_abi_6eb0af9200:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x0, x9
  b __Z24net_set_multiplayer_flagi
.globl __lom_abi_74732babb2
.p2align 2
__lom_abi_74732babb2:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  ubfx x16, x4, #0, #32
  mov x12, xzr
  bfi x12, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  mov x3, x12
  b __Z24army_send_free_prisonersiiic
.globl __lom_abi_74d9743384
.p2align 2
__lom_abi_74d9743384:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z30net_post_request_leader_packetii
.globl __lom_abi_770cf89b85
.p2align 2
__lom_abi_770cf89b85:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x2
  mov x10, xzr
  bfi x10, x16, #0, #64
  mov x0, x9
  mov x1, x10
  b __Z18cls9_helper_40a9d0P6EntityS0_
.globl __lom_abi_77baa8118e
.p2align 2
__lom_abi_77baa8118e:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  ubfx x16, x4, #0, #32
  mov x12, xzr
  bfi x12, x16, #0, #32
  ubfx x16, x5, #0, #32
  mov x13, xzr
  bfi x13, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  mov x3, x12
  mov x4, x13
  b __Z39army_get_nearest_enemy_at_loc_excludingiiiii
.globl __lom_abi_781d473f86
.p2align 2
__lom_abi_781d473f86:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z18army_helper_4ecd20P6Entityi
.globl __lom_abi_79084cfe02
.p2align 2
__lom_abi_79084cfe02:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x0, x9
  b __Z22army_is_group_in_fighti
.globl __lom_abi_7946f564cc
.p2align 2
__lom_abi_7946f564cc:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  ubfx x16, x4, #0, #32
  mov x12, xzr
  bfi x12, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  mov x3, x12
  b __Z23net_send_wield_artifactP6Entityiii
.globl __lom_abi_7b931c9486
.p2align 2
__lom_abi_7b931c9486:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x0, x9
  b __Z20scenario_send_selecti
.globl __lom_abi_7e9d13a953
.p2align 2
__lom_abi_7e9d13a953:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x0, x9
  b __Z24combat_set_cmd_1a_407c70i
.globl __lom_abi_7f2d9d214a
.p2align 2
__lom_abi_7f2d9d214a:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z18army_helper_4087b0P6Entity
.globl __lom_abi_8013e7caad
.p2align 2
__lom_abi_8013e7caad:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z21time_node_post_40c940P8G1BNodeC
.globl __lom_abi_80bfe4a750
.p2align 2
__lom_abi_80bfe4a750:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z18ids_collect_454fc0ii
.globl __lom_abi_8239c9f204
.p2align 2
__lom_abi_8239c9f204:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x2
  mov x10, xzr
  bfi x10, x16, #0, #64
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __Z18army_find_cone_dirP6EntityS0_i
.globl __lom_abi_82e29c118f
.p2align 2
__lom_abi_82e29c118f:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z23spell_send_cast_commandP7S405070
.globl __lom_abi_83988c2113
.p2align 2
__lom_abi_83988c2113:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z14army_tu_41e0d0P3Msg
.globl __lom_abi_845f12e34f
.p2align 2
__lom_abi_845f12e34f:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z6ent_idii
.globl __lom_abi_874d79de90
.p2align 2
__lom_abi_874d79de90:
  mov x16, x0
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x1, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x1, #32, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x12, xzr
  bfi x12, x16, #0, #32
  ubfx x16, x2, #32, #32
  mov x13, xzr
  bfi x13, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x14, xzr
  bfi x14, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  mov x3, x12
  mov x4, x13
  mov x5, x14
  b __ZN6D4Surf21surface_draw_rect_xorEiiiij
.globl __lom_abi_88bab76a87
.p2align 2
__lom_abi_88bab76a87:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z25unit_group_status5_449060l
.globl __lom_abi_89ac0febc5
.p2align 2
__lom_abi_89ac0febc5:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x0, x9
  b __Z9g7_4a8700s
.globl __lom_abi_8a83c12cd7
.p2align 2
__lom_abi_8a83c12cd7:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  mov x2, x9
  mov x3, x10
  mov x4, x11
  b __Z19autocalc_should_runP5G1DQ4jP10GameScriptii
.globl __lom_abi_8a9c5085bc
.p2align 2
__lom_abi_8a9c5085bc:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z25unit_group_status2_449790l
.globl __lom_abi_8fcc0efec9
.p2align 2
__lom_abi_8fcc0efec9:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x2
  mov x10, xzr
  bfi x10, x16, #0, #64
  mov x0, x9
  mov x1, x10
  b __Z19army_command_attackP6EntityS0_
.globl __lom_abi_908e08bde7
.p2align 2
__lom_abi_908e08bde7:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __Z30army_find_nearest_enemy_aroundP6Entityii
.globl __lom_abi_9092bb7100
.p2align 2
__lom_abi_9092bb7100:
  mov x16, x0
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x1, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x1, #32, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x12, xzr
  bfi x12, x16, #0, #32
  ubfx x16, x2, #32, #32
  mov x13, xzr
  bfi x13, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  mov x3, x12
  mov x4, x13
  b __ZN5G10Cp11clip_500650Eiiii
.globl __lom_abi_92d26f79ee
.p2align 2
__lom_abi_92d26f79ee:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x0, x9
  b __Z22army_get_nearest_enemyi
.globl __lom_abi_9464f58d6f
.p2align 2
__lom_abi_9464f58d6f:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z21net_post_pkt24_47fde0ii
.globl __lom_abi_94da225a47
.p2align 2
__lom_abi_94da225a47:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z28player_copy_first_bit_4a0ca0ii
.globl __lom_abi_96a9265971
.p2align 2
__lom_abi_96a9265971:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x2
  mov x10, xzr
  bfi x10, x16, #0, #64
  mov x0, x9
  mov x1, x10
  b __Z20army_command_berserkP6EntityS0_
.globl __lom_abi_9a61ffc050
.p2align 2
__lom_abi_9a61ffc050:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x0, x9
  b __Z22army_command_surrenderi
.globl __lom_abi_9b0170d3d2
.p2align 2
__lom_abi_9b0170d3d2:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __Z27net_send_set_city_initiatesiii
.globl __lom_abi_9c1f70b38c
.p2align 2
__lom_abi_9c1f70b38c:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x0, x9
  b __Z9g7_4b1e40i
.globl __lom_abi_9cc705f0bf
.p2align 2
__lom_abi_9cc705f0bf:
  mov x16, x0
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x1, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x2, #0, #32
  bfi x10, x16, #32, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  ubfx x16, x4, #0, #32
  bfi x11, x16, #32, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __ZN5G11Gr28map_view_count_visible_tilesE5G11Rc
.globl __lom_abi_9cee52ad07
.p2align 2
__lom_abi_9cee52ad07:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z22army_send_stealth_modeii
.globl __lom_abi_9d7df9b287
.p2align 2
__lom_abi_9d7df9b287:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z20dialog_layout_487ed0ii
.globl __lom_abi_9fcc278615
.p2align 2
__lom_abi_9fcc278615:
  mov x16, x0
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x1, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x2, x10
  b __Z19script_set_field_88P10GameScriptii
.globl __lom_abi_a0ad3cf2e7
.p2align 2
__lom_abi_a0ad3cf2e7:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z11army_ref_idPi
.globl __lom_abi_a23f9b20f4
.p2align 2
__lom_abi_a23f9b20f4:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z22send_army_merge_packetjj
.globl __lom_abi_a2f6a476c4
.p2align 2
__lom_abi_a2f6a476c4:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z27sprite_fill_missing_actionsP4G6Mp
.globl __lom_abi_a3363479b8
.p2align 2
__lom_abi_a3363479b8:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  ubfx x16, x4, #0, #32
  mov x12, xzr
  bfi x12, x16, #0, #32
  ubfx x16, x5, #0, #32
  mov x13, xzr
  bfi x13, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  mov x3, x12
  mov x4, x13
  b __Z24army_send_move_prisonersiiiii
.globl __lom_abi_a6e3a8c863
.p2align 2
__lom_abi_a6e3a8c863:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  ubfx x16, x4, #0, #32
  mov x12, xzr
  bfi x12, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  mov x3, x12
  b __Z26net_send_set_building_dataiiii
.globl __lom_abi_a8706d52a2
.p2align 2
__lom_abi_a8706d52a2:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z22send_player_go_messageii
.globl __lom_abi_ab274cdfe9
.p2align 2
__lom_abi_ab274cdfe9:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x2
  mov x10, xzr
  bfi x10, x16, #0, #64
  mov x0, x9
  mov x1, x10
  b __Z18army_cmd_30_405020P6EntityS0_
.globl __lom_abi_acf184a63b
.p2align 2
__lom_abi_acf184a63b:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x2
  mov x10, xzr
  bfi x10, x16, #0, #64
  mov x0, x9
  mov x1, x10
  b __Z18army_helper_403390P6EntityS0_
.globl __lom_abi_adb8497d3f
.p2align 2
__lom_abi_adb8497d3f:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z17army_merge_by_idsPi
.globl __lom_abi_af2c2996b6
.p2align 2
__lom_abi_af2c2996b6:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z22unit_eval_barter_valueii
.globl __lom_abi_b0b6015c18
.p2align 2
__lom_abi_b0b6015c18:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z25unit_group_status3_4496d0l
.globl __lom_abi_b167dd2d05
.p2align 2
__lom_abi_b167dd2d05:
  .cfi_startproc
  stp x29, x30, [sp, #-32]!
  .cfi_def_cfa_offset 32
  .cfi_offset 30, -24
  .cfi_offset 29, -32
  mov x29, sp
  str x1, [sp, #16]
  bl __ZN1T15table_pair_zeroEv
  ldr x16, [x29, #16]
  str x0, [x16, #0]
  mov x0, x16
  mov sp, x29
  ldp x29, x30, [sp], #32
  .cfi_def_cfa_offset 0
  .cfi_restore 30
  .cfi_restore 29
  ret
  .cfi_endproc
.globl __lom_abi_b2ce261f69
.p2align 2
__lom_abi_b2ce261f69:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __Z23send_set_terrain_packetiii
.globl __lom_abi_b34a85451d
.p2align 2
__lom_abi_b34a85451d:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x2
  mov x10, xzr
  bfi x10, x16, #0, #64
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __Z15army_is_in_coneP6EntityS0_i
.globl __lom_abi_b4127da079
.p2align 2
__lom_abi_b4127da079:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x16, x2
  mov x10, xzr
  bfi x10, x16, #0, #64
  mov x0, x9
  mov x1, x10
  b __Z22army_find_by_id_44c0c0iPi
.globl __lom_abi_b4a6412e8a
.p2align 2
__lom_abi_b4a6412e8a:
  .cfi_startproc
  stp x29, x30, [sp, #-32]!
  .cfi_def_cfa_offset 32
  .cfi_offset 30, -24
  .cfi_offset 29, -32
  mov x29, sp
  str x1, [sp, #16]
  bl __ZN1T18army_helper_pair_aEv
  ldr x16, [x29, #16]
  str x0, [x16, #0]
  mov x0, x16
  mov sp, x29
  ldp x29, x30, [sp], #32
  .cfi_def_cfa_offset 0
  .cfi_restore 30
  .cfi_restore 29
  ret
  .cfi_endproc
.globl __lom_abi_b59a4afc61
.p2align 2
__lom_abi_b59a4afc61:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x0, x9
  b __Z21army_find_attacker_ofi
.globl __lom_abi_b59eeafc86
.p2align 2
__lom_abi_b59eeafc86:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x16, x3
  mov x11, xzr
  bfi x11, x16, #0, #64
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __Z25unit_get_maintenance_costjiPj
.globl __lom_abi_ba147ae08d
.p2align 2
__lom_abi_ba147ae08d:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z29army_send_prisoner_and_escortii
.globl __lom_abi_ba922cbe9f
.p2align 2
__lom_abi_ba922cbe9f:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z25unit_group_status4_4495d0l
.globl __lom_abi_bb85e796d9
.p2align 2
__lom_abi_bb85e796d9:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x0, x9
  b __Z21send_tick_time_packeti
.globl __lom_abi_bc09d13cdd
.p2align 2
__lom_abi_bc09d13cdd:
  .cfi_startproc
  stp x29, x30, [sp, #-32]!
  .cfi_def_cfa_offset 32
  .cfi_offset 30, -24
  .cfi_offset 29, -32
  mov x29, sp
  str x1, [sp, #16]
  bl __ZN10GameScript3popEv
  ldr x16, [x29, #16]
  str x0, [x16, #0]
  str x1, [x16, #8]
  mov x0, x16
  mov sp, x29
  ldp x29, x30, [sp], #32
  .cfi_def_cfa_offset 0
  .cfi_restore 30
  .cfi_restore 29
  ret
  .cfi_endproc
.globl __lom_abi_bc16d5bef2
.p2align 2
__lom_abi_bc16d5bef2:
  mov x16, x0
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x1, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x2, #0, #32
  fmov s16, w16
  ubfx x16, x3, #0, #32
  fmov s17, w16
  mov x0, x9
  mov x1, x10
  fmov s0, s16
  fmov s1, s17
  b __ZN7M4a620019map_paint_elevationEiff
.globl __lom_abi_bcb5b5db63
.p2align 2
__lom_abi_bcb5b5db63:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x0, x9
  b __Z25input_wait_key_or_timeouti
.globl __lom_abi_be04570807
.p2align 2
__lom_abi_be04570807:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x0, x9
  b __Z21net_post_pkt18_480060i
.globl __lom_abi_c0e99eda4e
.p2align 2
__lom_abi_c0e99eda4e:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z28army_set_cmd_move_blk_404da0ji
.globl __lom_abi_c22c75c4db
.p2align 2
__lom_abi_c22c75c4db:
  mov x16, x0
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x1, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x1, #32, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __ZN3Map9loc_indexEii
.globl __lom_abi_c5563df031
.p2align 2
__lom_abi_c5563df031:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x0, x9
  b __Z25send_go_countdown_messagei
.globl __lom_abi_c58ef38847
.p2align 2
__lom_abi_c58ef38847:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x16, x3
  mov x11, xzr
  bfi x11, x16, #0, #64
  ubfx x16, x4, #0, #32
  mov x12, xzr
  bfi x12, x16, #0, #32
  ubfx x16, x5, #0, #32
  mov x13, xzr
  bfi x13, x16, #0, #32
  ubfx x16, x6, #0, #32
  mov x14, xzr
  bfi x14, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  mov x3, x12
  mov x4, x13
  mov x5, x14
  b __Z26net_send_transfer_artifactP6EntityiS0_iii
.globl __lom_abi_c6387c58c3
.p2align 2
__lom_abi_c6387c58c3:
  mov x16, x0
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x1, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x2, #0, #32
  bfi x10, x16, #32, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  ubfx x16, x4, #0, #32
  bfi x11, x16, #32, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __ZN7T49d7c015core_hit_49d7c0E7P49d7c0S0_
.globl __lom_abi_c657faba73
.p2align 2
__lom_abi_c657faba73:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z9g7_4a61e0ii
.globl __lom_abi_c7e2d13b62
.p2align 2
__lom_abi_c7e2d13b62:
  mov x16, x0
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x1
  mov x10, xzr
  bfi x10, x16, #0, #64
  mov x16, x2
  mov x11, xzr
  bfi x11, x16, #0, #64
  mov x0, x9
  mov x2, x10
  mov x3, x11
  b __Z20script_name_from_bufP10GameScriptiP11ScriptValuePv
.globl __lom_abi_c8a3ee830c
.p2align 2
__lom_abi_c8a3ee830c:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x0, x9
  b __Z9g7_4b6030i
.globl __lom_abi_cb5517edd4
.p2align 2
__lom_abi_cb5517edd4:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z14army_tu_41f810P3Msg
.globl __lom_abi_cc8a00dc36
.p2align 2
__lom_abi_cc8a00dc36:
  mov x16, x0
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x1, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x2, #0, #32
  fmov s16, w16
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  ubfx x16, x4, #0, #32
  fmov s17, w16
  ubfx x16, x5, #0, #32
  fmov s18, w16
  mov x0, x9
  mov x1, x10
  fmov s0, s16
  mov x2, x11
  fmov s1, s17
  fmov s2, s18
  b __ZN4E4Ls23map_check_line_of_sightEififf
.globl __lom_abi_cd91729c9a
.p2align 2
__lom_abi_cd91729c9a:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x2
  mov x10, xzr
  bfi x10, x16, #0, #64
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __Z23army_attack_gate_4019f0P6EntityS0_i
.globl __lom_abi_d039191f69
.p2align 2
__lom_abi_d039191f69:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z25net_send_destroy_buildingP6Entity
.globl __lom_abi_d28b19ca03
.p2align 2
__lom_abi_d28b19ca03:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z22army_dismiss_unit_sendii
.globl __lom_abi_d29758607d
.p2align 2
__lom_abi_d29758607d:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x2
  mov x10, xzr
  bfi x10, x16, #0, #64
  mov x0, x9
  mov x1, x10
  b __Z19army_command_subdueP6EntityS0_
.globl __lom_abi_d2b98479fd
.p2align 2
__lom_abi_d2b98479fd:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x0, x9
  b __Z12team_of_armyi
.globl __lom_abi_d38bb25248
.p2align 2
__lom_abi_d38bb25248:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z24send_army_reenter_packetjj
.globl __lom_abi_d4c53a94e1
.p2align 2
__lom_abi_d4c53a94e1:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z18army_helper_51f320Pc
.globl __lom_abi_d6956b17c9
.p2align 2
__lom_abi_d6956b17c9:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x0, x9
  b __Z9tu_51f400P7P51f400
.globl __lom_abi_dc9fa742a9
.p2align 2
__lom_abi_dc9fa742a9:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  ubfx x16, x4, #0, #32
  mov x12, xzr
  bfi x12, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  mov x3, x12
  b __Z20player_send_set_dataiiii
.globl __lom_abi_ddf4919da8
.p2align 2
__lom_abi_ddf4919da8:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z28net_send_do_special_buildingP6G2rEnti
.globl __lom_abi_de055b8bab
.p2align 2
__lom_abi_de055b8bab:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  ubfx x16, x4, #0, #32
  mov x12, xzr
  bfi x12, x16, #0, #32
  ubfx x16, x5, #0, #32
  mov x13, xzr
  bfi x13, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  mov x3, x12
  mov x4, x13
  b __Z18unit_data_set_sendiiiii
.globl __lom_abi_de10afd9c8
.p2align 2
__lom_abi_de10afd9c8:
  mov x16, x0
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x1, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x1, #32, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x12, xzr
  bfi x12, x16, #0, #32
  ubfx x16, x2, #32, #32
  mov x13, xzr
  bfi x13, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x14, xzr
  bfi x14, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  mov x3, x12
  mov x4, x13
  mov x5, x14
  b __ZN6E1Menu16rect_menu_4779b0Eiiiij
.globl __lom_abi_dff9f9e504
.p2align 2
__lom_abi_dff9f9e504:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x2
  mov x10, xzr
  bfi x10, x16, #0, #64
  mov x16, x3
  mov x11, xzr
  bfi x11, x16, #0, #64
  mov x0, x9
  mov x1, x10
  mov x2, x11
  b __Z21army_pick_ally_4057d0PiP6EntityS1_
.globl __lom_abi_e0bfe65689
.p2align 2
__lom_abi_e0bfe65689:
  mov x16, x0
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x1, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  mov x16, x3
  mov x12, xzr
  bfi x12, x16, #0, #64
  mov x0, x9
  mov x2, x10
  mov x3, x11
  mov x4, x12
  b __Z18script_name_to_bufP10GameScriptijiPv
.globl __lom_abi_e47d9d93ea
.p2align 2
__lom_abi_e47d9d93ea:
  mov x16, x0
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x1
  mov x10, xzr
  bfi x10, x16, #0, #64
  mov x0, x9
  mov x2, x10
  b __Z19script_set_path_660P10GameScriptiPKc
.globl __lom_abi_e611ac992b
.p2align 2
__lom_abi_e611ac992b:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  mov x16, x5
  mov x12, xzr
  bfi x12, x16, #0, #64
  mov x0, x9
  mov x1, x10
  mov x2, x11
  mov x4, x12
  b __Z27map_sprite_add_unit_to_armyiiiiPi
.globl __lom_abi_ea3ee5fa0e
.p2align 2
__lom_abi_ea3ee5fa0e:
  mov x16, x0
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x1
  mov x10, xzr
  bfi x10, x16, #0, #64
  mov x0, x9
  mov x2, x10
  b __Z19script_set_path_764P10GameScriptiPKc
.globl __lom_abi_eb86b416db
.p2align 2
__lom_abi_eb86b416db:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z30intel_grant_artifact_knowledgeii
.globl __lom_abi_ec0c9fa94e
.p2align 2
__lom_abi_ec0c9fa94e:
  mov x16, x0
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x1, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x1, #32, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x12, xzr
  bfi x12, x16, #0, #32
  ubfx x16, x2, #32, #32
  mov x13, xzr
  bfi x13, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  mov x3, x12
  mov x4, x13
  b __ZN4E1Cs8clip_subEiiii
.globl __lom_abi_f051297fea
.p2align 2
__lom_abi_f051297fea:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x0, x9
  b __Z22net_packet_type_lengthi
.globl __lom_abi_f5e1042a94
.p2align 2
__lom_abi_f5e1042a94:
  mov x16, x1
  mov x9, xzr
  bfi x9, x16, #0, #64
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z18army_helper_409bc0P6Entityi
.globl __lom_abi_f62b1d4faa
.p2align 2
__lom_abi_f62b1d4faa:
  mov x16, x0
  mov x9, xzr
  bfi x9, x16, #0, #64
  mov x16, x1
  mov x10, xzr
  bfi x10, x16, #0, #64
  ubfx x16, x2, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x12, xzr
  bfi x12, x16, #0, #32
  fmov w16, s0
  mov x13, xzr
  bfi x13, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  mov x3, x12
  mov x4, x13
  b __ZN4D2Sp13spiral_searchEPPiiii
.globl __lom_abi_f7d55ddfb1
.p2align 2
__lom_abi_f7d55ddfb1:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  ubfx x16, x3, #0, #32
  mov x11, xzr
  bfi x11, x16, #0, #32
  ubfx x16, x4, #0, #32
  mov x12, xzr
  bfi x12, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  mov x3, x12
  b __Z30army_send_thief_stole_resourceiiii
.globl __lom_abi_f8b2333547
.p2align 2
__lom_abi_f8b2333547:
  .cfi_startproc
  stp x29, x30, [sp, #-32]!
  .cfi_def_cfa_offset 32
  .cfi_offset 30, -24
  .cfi_offset 29, -32
  mov x29, sp
  str x1, [sp, #16]
  mov x8, x1
  bl __ZN5G4CUi17cursor_save_stateEv
  ldr x0, [sp, #16]
  ldp x29, x30, [sp], #32
  .cfi_def_cfa_offset 0
  .cfi_restore 30
  .cfi_restore 29
  ret
  .cfi_endproc
.globl __lom_abi_f9c4fd2274
.p2align 2
__lom_abi_f9c4fd2274:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x16, x2
  mov x10, xzr
  bfi x10, x16, #0, #64
  mov x0, x9
  mov x1, x10
  b __Z20player_send_set_nameiPKc
.globl __lom_abi_f9d917e8ea
.p2align 2
__lom_abi_f9d917e8ea:
  mov x16, x0
  mov x9, xzr
  bfi x9, x16, #0, #64
  fmov w16, s0
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __ZN5G11Se21set_city_combat_scaleEi
.globl __lom_abi_fa734e3a8c
.p2align 2
__lom_abi_fa734e3a8c:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x16, x3
  mov x11, xzr
  bfi x11, x16, #0, #64
  ubfx x16, x4, #0, #32
  mov x12, xzr
  bfi x12, x16, #0, #32
  mov x0, x9
  mov x1, x10
  mov x2, x11
  mov x3, x12
  b __Z26army_send_waypoints_attackiiPij
.globl __lom_abi_fb7d7d97fb
.p2align 2
__lom_abi_fb7d7d97fb:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z26intel_has_unknown_artifactii
.globl __lom_abi_fe6a87b2f7
.p2align 2
__lom_abi_fe6a87b2f7:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  mov x0, x9
  b __Z22army_is_being_attackedi
.globl __lom_abi_fea68bfbf5
.p2align 2
__lom_abi_fea68bfbf5:
  ubfx x16, x1, #0, #32
  mov x9, xzr
  bfi x9, x16, #0, #32
  ubfx x16, x2, #0, #32
  mov x10, xzr
  bfi x10, x16, #0, #32
  mov x0, x9
  mov x1, x10
  b __Z25art_post_packet_1d_429110ii
