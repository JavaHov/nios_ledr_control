
module nios_ledr_control (
	clk_clk,
	pio_external_connection_export,
	reset_reset_n,
	uart_external_connection_rxd,
	uart_external_connection_txd);	

	input		clk_clk;
	output	[9:0]	pio_external_connection_export;
	input		reset_reset_n;
	input		uart_external_connection_rxd;
	output		uart_external_connection_txd;
endmodule
