-- ==============================================================
-- Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2021.2 (64-bit)
-- Copyright 1986-2021 Xilinx, Inc. All Rights Reserved.
-- ==============================================================
library ieee; 
use ieee.std_logic_1164.all; 
use ieee.std_logic_unsigned.all;

entity pdit_qap_sa_sig_lut_i_i_ROM_AUTO_1R is 
    generic(
             DataWidth     : integer := 16; 
             AddressWidth     : integer := 5; 
             AddressRange    : integer := 32
    ); 
    port (
          address0      : in std_logic_vector(AddressWidth-1 downto 0); 
          ce0       : in std_logic; 
          q0         : out std_logic_vector(DataWidth-1 downto 0);
          reset     : in std_logic;
          clk       : in std_logic
    ); 
end entity; 


architecture rtl of pdit_qap_sa_sig_lut_i_i_ROM_AUTO_1R is 

signal address0_tmp : std_logic_vector(AddressWidth-1 downto 0); 
type mem_array is array (0 to AddressRange-1) of std_logic_vector (DataWidth-1 downto 0); 
signal mem : mem_array := (
    0 => "1111111111101010", 1 => "1111111111000111", 2 => "1111111110001111", 
    3 => "1111111100110011", 4 => "1111111010011100", 5 => "1111110110100111", 
    6 => "1111110000011010", 7 => "1111100110011101", 8 => "1111010110101100", 
    9 => "1110111110001110", 10 => "1110011001011010", 11 => "1101100100010001", 
    12 => "1100011100000101", 13 => "1011000001110001", 14 => "1001011010000110", 
    15 => "0111101100001110", 16 => "0110000000001000", 17 => "0100011110110101", 
    18 => "0011001101111011", 19 => "0010001111001111", 20 => "0001100001011101", 
    21 => "0001000001010010", 22 => "0000101011010001", 23 => "0000011100011101", 
    24 => "0000010010100111", 25 => "0000001100001000", 26 => "0000000111111000", 
    27 => "0000000101000111", 28 => "0000000011010100", 29 => "0000000010001001", 
    30 => "0000000001011001", 31 => "0000000000111001" );


begin 


memory_access_guard_0: process (address0) 
begin
      address0_tmp <= address0;
--synthesis translate_off
      if (CONV_INTEGER(address0) > AddressRange-1) then
           address0_tmp <= (others => '0');
      else 
           address0_tmp <= address0;
      end if;
--synthesis translate_on
end process;

p_rom_access: process (clk)  
begin 
    if (clk'event and clk = '1') then
        if (ce0 = '1') then 
            q0 <= mem(CONV_INTEGER(address0_tmp)); 
        end if;
    end if;
end process;

end rtl;

