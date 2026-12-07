<project xmlns="com.autoesl.autopilot.project" name="Ising_QAP" top="pdit_qap_sa">
    <includePaths/>
    <libraryPaths/>
    <Simulation>
        <SimFlow name="csim" csimMode="0" lastCsimMode="0"/>
    </Simulation>
    <files xmlns="">
        <file name="../sources/tb/tb_iqp.cpp" sc="0" tb="1" cflags=" -Wno-unknown-pragmas" csimflags=" -Wno-unknown-pragmas" blackbox="false"/>
        <file name="Ising_QAP/sources/pdit_iqp_sa.h" sc="0" tb="false" cflags="" csimflags="" blackbox="false"/>
        <file name="Ising_QAP/sources/pdit_iqp_sa.cpp" sc="0" tb="false" cflags="" csimflags="" blackbox="false"/>
    </files>
    <solutions xmlns="">
        <solution name="sol_annealing" status="inactive"/>
        <solution name="sol_iqp_annealing" status="active"/>
    </solutions>
</project>

