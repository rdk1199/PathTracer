section .text
global ray_intersects_triangles

; Test ray intersection between single ray and 8 triangles using Moller-Trumbore
; rdi is pointer to ray as array of 9 floats in form  (origin, direction, inv_dir) where
; inv_dir is the vector of inverses of direction i.e. if direction = (x,y,z) then inv_dir = (1/x,1/y,1/z)
; rsi contains pointer to 8 triangles as 72 floats (p0_x, p0_y, p0_z, e1_x, e1_y, e1_z, e2_x, e2_y, e2_z)
; rdx contains epsilon
; rcx = ptr to float[8] to place resulting t values - finding the min is left to the caller for now
; return = bitmask - i'th bit set = i'th triangle hit, where i goes from lsb to msb


ray_intersects_triangles:
  mov rcx, rdx                         ; shift the arguments around to match the above comment - TODO: fix this properly
  movd edx, xmm0
  vbroadcastss ymm0, [rdi + 12]        ; 8 copies of dir.x
  vbroadcastss ymm1, [rdi + 16]        ; 8 copies of dir.y
  vbroadcastss ymm2, [rdi + 20]        ; 8 copies of dir.z
  vmovups      ymm3, [rsi + 192]       ; e2_x values
  vmovups      ymm4, [rsi + 224]       ; e2_y values
  vmovups      ymm5, [rsi + 256]       ; e2_z values
  vmulps       ymm6, ymm1, ymm5        ; compute ray_cross_edge2 = cross(ray.dir, triangle.e2)
  vmulps       ymm7, ymm2, ymm4
  vsubps       ymm6, ymm6, ymm7        ; ymm6 = ray_cross_edge2.x
  vmulps       ymm8, ymm2, ymm3
  vmulps       ymm9, ymm0, ymm5
  vsubps       ymm8, ymm8, ymm9        ; ymm8 = ray_cross_edge2.y
  vmulps       ymm10, ymm0, ymm4       
  vmulps       ymm11, ymm1, ymm3
  vsubps       ymm10, ymm10, ymm11     ; ymm10 = ray_cross_edge2.z
  vmovups      ymm12, [rsi + 96]       ; ymm12 = e1_x values
  vmovups      ymm13, [rsi + 128]      ; ymm13 = e1_y values
  vmovups      ymm14, [rsi + 160]      ; ymm14 = e1_z values
  vxorps       ymm15, ymm15, ymm15     ; ymm15 = 8 0.0f's, to compute det
  vfmadd231ps  ymm15, ymm6,  ymm12
  vfmadd231ps  ymm15, ymm8,  ymm13
  vfmadd231ps  ymm15, ymm10, ymm14     ; ymm15 = det = dot(triangle.e1, ray_cross_edge2)
  vmovd        xmm7, edx
  vbroadcastss ymm7, xmm7              ; ymm7 = 8 copies of epsilon
  mov          r8, 0x7FFFFFFF         
  vmovd        xmm9, r8d
  vbroadcastss ymm9, xmm9              
  vpand        ymm9, ymm9, ymm15       ; ymm9 = abs(det) (masked out sign bit)
  vcmpps       ymm11, ymm9, ymm7, 13   ; check abs(det) >= epsilon , bitmask in ymm11
  mov          r8, 0x3f800000          ; r8 = 1.0f
  vmovd        xmm9, r8d
  vbroadcastss ymm9, xmm9              ; ymm9 = 8 copies of 1.0f
  vdivps       ymm15, ymm9, ymm15      ; ymm15 = 1/det
  vbroadcastss ymm0, [rdi]             ; 8 copies of origin.x
  vbroadcastss ymm1, [rdi + 4]         ; 8 copies of origin.y
  vbroadcastss ymm2, [rdi + 8]         ; 8 copies of origin.z
  vmovups      ymm3, [rsi]             ; p0_x values
  vmovups      ymm4, [rsi + 32]        ; p0_y values
  vmovups      ymm5, [rsi + 64]        ; p0_z values
  vsubps       ymm0, ymm0, ymm3        
  vsubps       ymm1, ymm1, ymm4
  vsubps       ymm2, ymm2, ymm5        ; ymm0,1,2 hold s = origin - triangle.p0
  vxorps       ymm3, ymm3, ymm3        ; ymm3 = 8 0.0f's
  vfmadd231ps  ymm3, ymm0, ymm6
  vfmadd231ps  ymm3, ymm1, ymm8
  vfmadd231ps  ymm3, ymm2, ymm10
  vmulps       ymm3, ymm3, ymm15       ; ymm3 = u = inv_det * dot(s, ray_cross_edge2)
  vxorps       ymm6, ymm6              ; ymm6 = 0
  vsubps       ymm6, ymm6, ymm7        ; ymm6 = -epsilon
  vcmpps       ymm8, ymm3, ymm6, 13    ; check that u >= -epsilon -> bit mask in ymm8
  vpand        ymm11, ymm8, ymm11      ; update valid bitmask
  vmovd        xmm10, r8d              
  vbroadcastss ymm10, xmm10            ; ymm10 = 8 copies of 1.0
  vsubps       ymm10, ymm3, ymm10      ; ymm10 = u - 1.0
  vcmpps       ymm8,  ymm10, ymm7, 2   ; check u -1.0 <= epsilon -> bit mask in ymm8
  vpand        ymm11, ymm8, ymm11      ; update valid bitmask
  vmulps       ymm4,  ymm1, ymm14      ; compute s_cross_e1
  vfnmadd231ps ymm4,  ymm2, ymm13      ; ymm4 = s_cross_e1.x
  vmulps       ymm5,  ymm2, ymm12
  vfnmadd231ps ymm5,  ymm0, ymm14      ; ymm5 = s_cross_e1.y
  vmulps       ymm9,  ymm0, ymm13    
  vfnmadd231ps ymm9,  ymm1, ymm12      ; ymm9 = s_cross_e1.z
  vbroadcastss ymm0, [rdi + 12]        ; 8 copies of dir.x - TODO: Is this duplicate load avoidable?
  vbroadcastss ymm1, [rdi + 16]        ; 8 copies of dir.y
  vbroadcastss ymm2, [rdi + 20]        ; 8 copies of dir.z
  vxorps       ymm8, ymm8, ymm8        ; ymm8 = 8 copies of 0.0f
  vfmadd231ps  ymm8, ymm0, ymm4      
  vfmadd231ps  ymm8, ymm1, ymm5 
  vfmadd231ps  ymm8, ymm2, ymm9        ; ymm8 = dot(dir, s_cross_e1)
  vmulps       ymm8, ymm8, ymm15       ; ymm8 = v = inv_det * dot(dir, s_cross_e1)
  vcmpps       ymm12, ymm8, ymm6, 13   ; check v >= -epsilon
  vpand        ymm11, ymm11, ymm12     ; update valid bitmask
  vaddps       ymm10, ymm10, ymm8      ; ymm10 = u + v - 1.0
  vcmpps       ymm10, ymm10, ymm7, 2   ; check u + v -1.0 <= epsilon
  vpand        ymm11, ymm11, ymm10     ; update valid bitmask
  vmovups      ymm3, [rsi + 192]       ; e2_x values - TODO: Is this duplicate load avoidable?
  vmovups      ymm6, [rsi + 224]       ; e2_y values
  vmovups      ymm8, [rsi + 256]       ; e2_z values
  vxorps       ymm13, ymm13, ymm13     ; ymm13 = 8 copies of 0.0f
  vfmadd231ps  ymm13, ymm3, ymm4
  vfmadd231ps  ymm13, ymm6, ymm5
  vfmadd231ps  ymm13, ymm8, ymm9       ; ymm13 = dot(triangle.e2, s_cross_e1)
  vmulps       ymm13, ymm13, ymm15     ; ymm13 = t = inv_det * dot(triangle.e2, s_cross_e1)
  vcmpps       ymm14, ymm13, ymm7, 13  ; check t >= epsilon
  vpand        ymm11, ymm11, ymm14     ; update valid bitmask
  vmovups      [rcx], ymm13            ; move t values into return array
  vmovmskps    eax, ymm11              ; return hit bitmask
  ret
