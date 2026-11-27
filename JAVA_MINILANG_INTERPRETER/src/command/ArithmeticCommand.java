package command;
import java.util.TreeMap;
import model.Variable;
import exception.InterpreterException;
public class ArithmeticCommand extends Command
	{private String operation;
     private String var1, var2, result;
     public ArithmeticCommand(String op, String a, String b, String r)
     	{operation = op;
         var1 = a;
         var2 = b;
         result = r;}
     public void execute(TreeMap<String, Variable> variables) throws InterpreterException
     	{if(!variables.containsKey(var1) || !variables.containsKey(var2))
            {throw new InterpreterException("Variable Not Found");}
         Variable obj1 = variables.get(var1);
         Variable obj2 = variables.get(var2);
         if(obj1.datatype.equals("string") && obj2.datatype.equals("string"))
         	{if(!operation.equals("add"))
                {throw new InterpreterException("Strings Support Only Add Operation");}
             Variable resultObj = new Variable("string",obj1.value.toString() + obj2.value.toString());
             variables.put(result, resultObj);
             System.out.println(result + " Stored Successfully");
            return;}
         if((!obj1.datatype.equals("int") && !obj1.datatype.equals("float")) ||
           (!obj2.datatype.equals("int") && !obj2.datatype.equals("float")))
            {throw new InterpreterException("Arithmetic Supports Only Numbers");}
         float a = ((Number)obj1.value).floatValue();
         float b = ((Number)obj2.value).floatValue();
         float ans;
         if(operation.equals("add"))
            {ans = a + b;}
         else if(operation.equals("subtract"))
            {ans = a - b;}
         else if(operation.equals("multiply"))
            {ans = a * b;}
         else if(operation.equals("divide"))
         	{if(b == 0)
                {throw new InterpreterException("Division By Zero");}
            ans = a / b;}
         else
            {throw new InterpreterException("Invalid Operation");}
         Variable resultObj;
         if(obj1.datatype.equals("int") && obj2.datatype.equals("int") &&
           !operation.equals("divide"))
            {resultObj = new Variable("int", (int)ans);}
        else
            {resultObj = new Variable("float", ans);}
        variables.put(result, resultObj);
        System.out.println(result + " Stored Successfully");}}