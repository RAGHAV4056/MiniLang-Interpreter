package command;
import java.util.TreeMap;
import model.Variable;
import exception.InterpreterException;
public class CompareCommand extends Command
	{private String a, b;
     public CompareCommand(String x, String y)
     	{a = x;
         b = y;}
     public void execute(TreeMap<String, Variable> variables) throws InterpreterException
     	{if(!variables.containsKey(a) || !variables.containsKey(b))
            {throw new InterpreterException("Variable Not Found");}
         Variable obj1 = variables.get(a);
         Variable obj2 = variables.get(b);
         if((!obj1.datatype.equals("int") && !obj1.datatype.equals("float")) ||
           (!obj2.datatype.equals("int") && !obj2.datatype.equals("float")))
            {throw new InterpreterException("Compare Supports Only Numbers");}
         float x = ((Number)obj1.value).floatValue();
         float y = ((Number)obj2.value).floatValue();
        if(x>y)
            {System.out.println(a + " > " + b);}
        else if(x<y)
            {System.out.println(a + " < " + b);}
        else
            {System.out.println(a + " == " + b);}}}