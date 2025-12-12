Module register
    Public x_screen As Single
    Public y_screen As Single
    'caculater register definition
    Public caculbr As Integer           'sums
    Public caculbll As Integer          'range left
    Public caculblr As Integer          'range left
    Public cacutest As Integer          'range test
    Public caculbr1 As Integer          'sums
    'setrandompus register definition
    Public randompus(36) As Integer
    Public randompusyes(36) As Integer
    Public srp_f As Boolean

    'mainform watt register definition
    Public watt(26) As Integer
    Public wattyes(26) As Integer
    Public wattyescnt As Integer
    Public wabut_f As Boolean
    Public radiout As Integer
    Public vswr0 As Single
    Public vswr1 As Single
    Public vswrlowb As Single
    Public vswrhighb As Single
    Public vswrout As Single

    'mainform standard register definition
    Public std(62) As Integer
    Public stdyes(62) As Integer
    Public std_f As Boolean
    Public stdshow(34) As Single
    Public pulse_cnt As Integer
    Public pulse_cnt1 As Integer
    Public pulse_mod As Integer
    Public pulse_onoff As Integer
    Public ryaryb As Integer
    Public rya_f As Boolean
    Public ryb_f As Boolean

    'mainform buttons flag
    Public butt1_f As Boolean
    Public butt2_f As Boolean
    Public butt3_f As Boolean
    Public butt4_f As Boolean
    Public butt5_f As Boolean
    Public butt6_f As Boolean

    'mainform rs232 set
    Public point_cnt As Integer
    Public mode As Integer
    Public InByte() As Byte
    Public inbyte1() As Byte
    Public inbyte_m0(52) As Byte
    Public inbyte_m1(28) As Byte
    Public inbyte_m2(200) As Byte
    Public inbyte_m3(8) As Byte
    Public index As Integer
    Public ReadCount As Integer
    Public chacksum As Integer
    Public chk0 As Integer
    Public chk1 As Integer

    'setupform definition
    Public setpus(27) As Integer
    Public swu(12) As Long
    Public swm(12) As Long
    Public swd(12) As Long
    Public geset(4) As Integer

    'pus text definition
    Public pusupdata() As Integer = {"1", "26", "10", "1", "26", "10", "1", "26", "10", "1", "26", "10", "1", "26", "10", "1", "26", "10", "1", "1", "1", "100", "1", "1", "11111", "22222", "33333"}
    '                                                        5                           10                          15                          20                    24
    Public pusdowndata() As Integer = {"5000", "60000", "120", "5000", "60000", "120", "5000", "60000", "120", "5000", "60000", "120", "5000", "60000", "120", "5000", "60000", "120", "100", "5000", "10000", "60000", "120", "120", "44444", "55555", "66666"}
    '                                                                      5                                      10                                      15                                     20                              24
    Public pustext() As String = {"01¡BPUSE WIDTH OF STANDARD 1", "02¡BCYCLE OF STANDARD 1", "03¡BVOLT OF STANDARD 1", "04¡BPUSE WIDTH OF STANDARD 2", "05¡BCYCLE OF STANDARD 2", "06¡BVOLT OF STANDARD 2", "07¡BPUSE WIDTH OF STANDARD 3", "08¡BCYCLE OF STANDARD 3", "09¡BVOLT OF STANDARD 3", "10¡BPUSE WIDTH OF STANDARD 4", "11¡BCYCLE OF STANDARD 4", "12¡BVOLT OF STANDARD 4", "13¡BPUSE WIDTH OF  STANDARD 5", "14¡BCYCLE OF STANDARD 5", "15¡BVOLT OF STANDARD 5", "16¡BPUSE WIDTH OF STANDARD 6", "17¡BCYCLE OF STANDARD 6", "18¡BVOLT OF STANDARD 6", "19¡BDOWN LIMIT OF PUSE WIDTH", "20¡BUP LIMIT OF PUSE WIDTH", "21¡BDOWN LIMIT OF PUSE CYCLE", "22¡BUP LIMIT OF PUSE CYCLE", "23¡BDOWN LIMIT OF PUSE VOLT", "24¡BUP LIMIT OF PUSE VOLT", "25¡BPUSE WIDTH OF TUNER", "26¡BPUSE CYCLE OF TUNER", "27¡BPUSE VOLT OF TUNER"}
    Public pusini() As Integer = {"10", "1000", "50", "10", "1000", "50", "10", "1000", "50", "10", "1000", "50", "10", "1000", "50", "10", "1000", "50", "10", "1000", "100", "1000", "10", "120", "20", "500", "100"}
    '                                                         5                               10                                15                                20                                25                              
    Public pusunit() As String = {"[ 0.1 us ]", "[ 0.1 us ]", "[ 0.1 V ]", "[ 0.1 us ]", "[ 0.1 us ]", "[ 0.1 V ]", "[ 0.1 us ]", "[ 0.1 us ]", "[ 0.1 V ]", "[ 0.1 us ]", "[ 0.1 us ]", "[ 0.1 V ]", "[ 0.1 us ]", "[ 0.1 us ]", "[ 0.1 V ]", "[ 0.1 us ]", "[ 0.1 us ]", "[ 0.1 V ]", "[ 0.1 us ]", "[ 0.1 us ]", "[ 0.1 us ]", "[ 0.1 us ]", "[ 0.1 V ]", "[ 0.1 V ]", "[ 0.1 us ]", "[ 0.1 us ]", "[ 0.1 V ]"}
    '                                                                                           5                                                                  10                                                                   15                                                                  20                                                                 25
    Public pus_cnt As Integer

    'watt text definition
    Public watttext() As String = {"01¡BTX OUTPUT ZERO", "02¡BTX OUTPUT GAIN", "03¡BTX REV ZERO", "04¡BTX REV GAIN", "05¡BTWT I/P ZERO", "06¡BTWT I/P GAIN", "07¡BSYS I/P ZERO", "08¡BSYS I/P GAIN", "09¡BDRIVER I/P ZERO", "10¡BDRIVER I/P GAIN", "11¡BLOCAL I/P ZERO", "12¡BLOCAL I/P GAIN"}
    '                                                                                                                           5                                                                                                        10
    Public wattupdata() As Integer = {"0", "1", "0", "1", "0", "1", "0", "1", "0", "1", "0", "1"}
    '                                                      5                       10
    Public wattdowndata() As Integer = {"4000", "65535", "4000", "65535", "4000", "65535", "4000", "65535", "4000", "65535", "4000", "65535"}
    '                                                                        5                                         10
    Public wattini() As Integer = {"2048", "100", "2048", "100", "2048", "100", "2048", "100", "2048", "100", "2048", "100"}
    '                                                              5                                    10
    Public watt_cnt As Integer




End Module
