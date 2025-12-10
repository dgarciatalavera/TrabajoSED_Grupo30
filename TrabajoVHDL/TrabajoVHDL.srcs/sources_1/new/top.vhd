library IEEE;
use IEEE.STD_LOGIC_1164.ALL;


entity top is
    PORT ( 
            pushbutton : IN std_logic;
            clk: IN std_logic;
            reset: IN std_logic;
            LED: OUT std_logic_vector(0 to 3)
    );
END top;

Architecture structural of top is

signal syn_edg, edg_fsm : std_logic;

COMPONENT fsm is
    PORT (
        reset : in std_logic;
        clk : in std_logic;
        pushbutton : in std_logic;
        light : out std_logic_vector(0 to 3)
    );
END COMPONENT;

COMPONENT SYNCHRNZR
    PORT (
        CLK:  IN std_logic;
        ASYNC_IN : IN std_logic;
        SYNC_OUT: OUT std_logic
        );
END COMPONENT;

COMPONENT EDGEDTCTR
    PORT (
        CLK:  IN std_logic;
        SYNC_IN : IN std_logic;
        EDGE: OUT std_logic
        );
END COMPONENT;

begin

Inst_fsm : fsm PORT MAP (
        RESET => reset,
        CLK => clk,
        PUSHBUTTON => edg_fsm,
        LIGHT => LED
);
          
Inst_SYNCHRNZR: SYNCHRNZR PORT MAP(
    CLK => clk,
    ASYNC_IN => pushbutton,
    SYNC_OUT => syn_edg
);

Inst_EDGEDTCTR: EDGEDTCTR PORT MAP (
    CLK => clk,
    SYNC_IN => syn_edg,
    EDGE => edg_fsm
);

end structural;