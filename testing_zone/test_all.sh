RED='\033[0;31m'
CYA='\033[0;36m'
GRE='\033[0;32m'
ORA='\033[0;33m'
NC='\033[0m'

rm *.log
rm a.out
rm test_aout.c

echo "${RED}===========memory verification=========${NC}"

echo "\n${CYA}========failed map=====================${NC}\n"
echo "-----ft_nm-----"
valgrind ./ft_nm hello
echo "${ORA}-----nm ------"
nm hello
read -p "Press enter to continue" y
clear

echo "\n${CYA}========non existant args=====================${NC}\n"
valgrind ./ft_nm this_file_does_not exist this one also
echo "${ORA}-----nm ------"
nm this_file_does_not exist this one also
read -p "Press enter to continue" y
clear

echo "\n${CYA}========a.out is missing=====================${NC}\n"
valgrind ./ft_nm
echo "${ORA}-----nm ------"
nm
read -p "Press enter to continue" y
clear

echo "\n${CYA}========a.out is present=====================${NC}\n"
echo "${RED} Press enter for Creating an a.out..."
read -p "" y
echo "int main() { return(0); }" > test_aout.c 
gcc test_aout.c
valgrind ./ft_nm
echo "${ORA}-----nm ------"
nm
read -p "Press enter to continue" y
clear

echo "\n${CYA}========correct format=====================${NC}\n"
echo "The following script compares our ft_nm to nm"
echo "Errors are not compared for many reasons that I will explain"
read -p "Press enter to continue" y
./new_script_bis.sh ./ft_nm a.out
rm a.out
rm test_aout.c
read -p "Press enter to continue" y
clear

echo "\n${CYA}========garbage flags =====================${NC}\n"
echo "\nft_nm -assdfksdfdaadfkljasdfsadfds -asdfsdfgdsfgdfgdfs\n"
valgrind ./ft_nm -assdfksdfdaadfkljasdfsadfds -asdfsdfgdsfgdfgdfs
read -p "Press enter to continue" y
clear



echo "===========bin x64====================="
./new_script_bis.sh ./ft_nm test/bin/bin1_x64
read -p "Press enter to continue " y
./new_script_bis.sh ./ft_nm test/bin/bin2_x64
read -p "Press enter to continue " y
./new_script_bis.sh ./ft_nm test/bin/bin3_x64
read -p "Press enter to continue " y
./new_script_bis.sh ./ft_nm test/bin/bin4_x64
read -p "Press enter to continue " y
echo "===========bin x32====================="
./new_script_bis.sh ./ft_nm test/bin/bin2_x32
read -p "Press enter to continue " y
echo "===========lib========================="
./new_script_bis.sh ./ft_nm test/lib/lib1_x32.so
read -p "Press enter to continue " y
./new_script_bis.sh ./ft_nm test/lib/lib1_x64.so
read -p "Press enter to continue " y
echo "===========obj========================="
./new_script_bis.sh ./ft_nm test/obj/obj1_x32.o
read -p "Press enter to continue " y
./new_script_bis.sh ./ft_nm test/obj/obj1_x64.o
read -p "Press enter to continue " y
./new_script_bis.sh ./ft_nm test/obj/obj2_x32.o
read -p "Press enter to continue " y
./new_script_bis.sh ./ft_nm test/obj/obj2_x64.o
read -p "Press enter to continue " y
./new_script_bis.sh ./ft_nm test/obj/obj3_x32.o
read -p "Press enter to continue " y
./new_script_bis.sh ./ft_nm test/obj/obj3_x64.o
read -p "Press enter to continue " y
./new_script_bis.sh ./ft_nm test/obj/obj4_x32.o
read -p "Press enter to continue " y
./new_script_bis.sh ./ft_nm test/obj/obj4_x64.o
read -p "Press enter to continue " y
echo "=============md========================="
./new_script_bis.sh ./ft_nm test/md/dup32/demo32
read -p "Press enter to continue " y
./new_script_bis.sh ./ft_nm test/md/dup-nm-demo/demo
read -p "Press enter to continue " y
echo "=============casN0==================="
./new_script_bis.sh ./ft_nm test/edge_case_N/test.o
read -p "Press enter to continue " y

