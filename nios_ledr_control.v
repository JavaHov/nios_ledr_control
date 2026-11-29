
module nios_ledr_control(

	input wire 					MAX10_CLK1_50,
	input wire					[1:0] KEY,
	output wire					[9:0] LEDR,
	inout  wire 				[35:0] GPIO
	
	

);

	nios_system u0 (

        .clk_clk                        (MAX10_CLK1_50),                        //                      clk.clk
        .pio_external_connection_export (LEDR), //  pio_external_connection.export
        .reset_reset_n                  (KEY[0]),                  //                    reset.reset_n
        .uart_external_connection_rxd   (GPIO[0]),   // uart_external_connection.rxd
        .uart_external_connection_txd   (GPIO[1])    //                         .txd
	);
	
endmodule