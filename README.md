# JameBoy
GameBoy emulator

# Progress 

Marked X when considered feature complete. "..." indicates the feature is in progress and somewhat functional, but there are either components missing, or implementation is not T/M cycle accurate. No marking indicates the feature implementation has not been started yet.

- [x] CPU
- [ ... ] MMU/Address Bus
- [x] Interrupt Handling
- [ ... ] Clock Timer
- [ ... ] PPU
- [ ] Joypad
- [ ... ] MBC
- [ ] APU

# Tests Which Pass
## Blarggs Tests
 - [x] CPU instruction tests
 - [ ] DMG sound tests (not yet applicable, APU not implemented)
 - [ ] CGB sound tests (not yet applicable, APU + CGB functionality not implemented)
 - [x] Instruction timing tests
 - [x] Interrupt timing tests
 - [x] Memory timing tests
 - [ ] OAM bug

## Mooneye Acceptance Tests

T-Cycle Instruction Accuracy Tests

- [x] ADD SP,e timing test
- [ ] Boot ROM tests (not applicable, boot rom is not emulated here)
- [x] Conditional function call tests
- [x] Unconditonal function call tests
- [x] Disable interrupt timing tests
- [x] Enable interrupt timing tests
- [x] Rapid DI/EI toggling tests
- [x] DIV timer tests
- [x] HALT timing tests
- [x] IF/IE flag update timing tests
- [x] Interrupt timing tests
- [x] Jump instruction timing tests
- [x] OAM DMA timing tests
- [x] Push/pop stack tests
- [x] Conditional return from function timing tests
- [x] Unconditional return from function timing tests
- [x] Return from interrupt timing tests
- [x] Return to specific address timing tests
- [x] DAA accuracy tests

Bit correctness

- [x] OAM read/write tests
- [x] Flag update correctness tests
- [ ] Unused hardware IO register tests

Interrupts

- [x] IE/IF reset on high byte stack push test

## PPU Rendering Tests

- [x] DMG Acid 2 Test
