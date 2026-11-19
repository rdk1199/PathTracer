section .text
global ray_intersects_aabbs

; Test ray intersection between single ray and 8 AABBs using the slab method
; rdi is pointer to ray as array of 9 floats in form  (origin, direction, inv_dir) where
; inv_dir is the vector of inverses of direction i.e. if direction = (x,y,z) then inv_dir = (1/x,1/y,1/z)
; rsi contains pointer to AABB mins as 24 floats as (mins_x, mins_y, mins_z)
; rdx contains pointer to AABB maxs as 24 floats as (maxs_x, maxs_y, maxs_z)
; return = bool - True iff any aabb was hit (we may come back and add the actual hit point(s) later)

ray_intersects_aabbs:
  xor rax, rax                  ; 
  vbroadcastss ymm0, [edi]      ; 8 copies of origin.x
  vbroadcastss ymm1, [edi + 4]  ; 8 copies of origin.y
  vbroadcastss ymm2, [edi + 8]  ; 8 copies of origin.z
  vmovups ymm3, [esi]           ; AABB x mins
  vmovups ymm4, [esi + 32]      ; AABB y mins
  vmovups ymm5, [esi + 64]      ; AABB z mins
  vmovups ymm6, [edx]           ; AABB x maxs
  vmovups ymm7, [edx + 32]      ; AABB y maxs
  vmovups ymm8, [edx + 64]      ; AABB z maxs
  vsubps ymm3, ymm3, ymm0
  vsubps ymm6, ymm6, ymm0
  vsubps ymm4, ymm4, ymm1
  vsubps ymm7, ymm7, ymm1
  vsubps ymm5, ymm5, ymm2
  vsubps ymm8, ymm8, ymm2
  vbroadcastss ymm9, [edi + 24]  ; 8 copies of inv_dir.x 
  vbroadcastss ymm10, [edi + 28] ; 8 copies of inv_dir.y
  vbroadcastss ymm11, [edi + 32] ; 8 copies of inv_dir.z
  vmulps ymm3, ymm3, ymm9        ; t1
  vmulps ymm6, ymm6, ymm9        ; t2
  vmulps ymm4, ymm4, ymm10       ; t3
  vmulps ymm7, ymm7, ymm10       ; t4
  vmulps ymm5, ymm5, ymm11       ; t5
  vmulps ymm8, ymm8, ymm11       ; t6
  vminps ymm9, ymm3, ymm6        ; min(t1, t2)
  vminps ymm10, ymm4, ymm7        ; min(t3, t4)
  vminps ymm11, ymm5, ymm8        ; min(t5, t6)
  vmaxps ymm9, ymm9, ymm10
  vmaxps ymm9, ymm9, ymm11       ; t_min's
  vmaxps ymm12, ymm3, ymm6       ; max(t1, t2)
  vmaxps ymm13, ymm4, ymm7       ; max(t3, t4)
  vmaxps ymm14, ymm5, ymm8       ; max(t5, t6)
  vminps ymm12, ymm12, ymm13  
  vminps ymm12, ymm12, ymm14     ; t_max's
  vxorps ymm0, ymm0, ymm0        ; set ymm = 8 0.0f's
  vcmpps ymm1, ymm0, ymm12, 1    ; check if 0 < t_max
  vcmpps ymm2, ymm9, ymm12, 1    ; check if t_min < t_max
  vpand  ymm0, ymm1, ymm2        ; valid entries have their bitmasks set for both, so this or will get final valid entries
  vpmovmskb eax, ymm0            ; nonzero if at least one entry is valid, 0 otherwise  
  ret







